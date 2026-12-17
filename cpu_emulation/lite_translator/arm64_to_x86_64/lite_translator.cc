/*
 * Copyright (C) 2026 utzcoz
 *
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *      http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

#include "lite_translator.h"

#include <cstddef>

#include "berberis/base/checks.h"
#include "berberis/base/macros.h"
#include "berberis/code_gen_lib/code_gen_lib.h"
#include "berberis/guest_state/guest_state.h"

namespace berberis {

using Register = LiteTranslator::Register;
using Condition = LiteTranslator::Condition;

//
// Region exit methods.
//

// Capture host MXCSR cumulative exception bits and OR-mirror them into
// emulated_fpsr at ARM FPSR bit positions, before exiting the JIT region.
//
// Why at region exit, not per FP op: the System V x86_64 ABI treats MXCSR
// exception bits 0-5 as caller-saved status flags, so the C++ runtime in the
// dispatch path (berberis_HandleInterpret, InterpretBatch, ...) is permitted
// to clobber them. A lazy mirror in the interpreter MRS-FPSR handler reads
// MXCSR after that C++ has already run and may have wiped the bits set by
// JIT-emitted DIVSS/MULSS/SQRTSS/etc. Capturing here, while still in JIT
// context, preserves the cumulative state for the interpreter to read out
// of emulated_fpsr.
//
//   MXCSR[0] IE (invalid)   -> FPSR[0] IOC
//   MXCSR[1] DE (denormal)  -> FPSR[7] IDC
//   MXCSR[2] ZE (div-zero)  -> FPSR[1] DZC
//   MXCSR[3] OE (overflow)  -> FPSR[2] OFC
//   MXCSR[4] UE (underflow) -> FPSR[3] UFC
//   MXCSR[5] PE (inexact)   -> FPSR[4] IXC
//
// (ARM ARM C5.2.8 / Intel SDM 11.6.6.)
//
// The translated code below uses rax/rcx/rdx as scratches (caller-saved at the
// region boundary) and a 4-byte slot at [rsp] inside the JIT region's
// kFrameSizeAtTranslatedCode-byte frame (already reserved by
// berberis_RunGeneratedCode).
void LiteTranslator::EmitMxcsrToFpsrMirror() {
  // skip mirror entirely if no SIMD/FP op was emitted in
  // the region: MXCSR cannot have been dirtied by this region, so the mirror
  // would only OR in already-stale bits (which are no-ops) at significant
  // host cost. Integer-only hot loops like CdEntryMapZip32::AddToMap probe
  // hit 9+ region exits per iteration; this elides the ~12-insn mirror per
  // exit. Correctness: any earlier region's MXCSR bits were already mirrored
  // into emulated_fpsr at *its* exit, and the dispatch-loop C++ between
  // regions can only clear MXCSR exception bits (caller-saved per SysV
  // x86_64 ABI 3.2.1), not set them.
  if (!fp_dirty_) {
    return;
  }
  // stmxcsr [rsp]
  as_.Stmxcsr({.base = as_.rsp, .disp = 0});
  // eax = MXCSR & 0x3F  (isolate exception bits 0-5)
  as_.Movzxbl(as_.rax, {.base = as_.rsp, .disp = 0});
  as_.Andl(as_.rax, int32_t{0x3F});
  // edx = IE (bit 0 -> IOC bit 0)
  as_.Movl(as_.rdx, as_.rax);
  as_.Andl(as_.rdx, int32_t{0x01});
  // ecx = (eax >> 1) & 0x1E  -- {ZE,OE,UE,PE} bits 2..5 -> {DZC,OFC,UFC,IXC} bits 1..4
  as_.Movl(as_.rcx, as_.rax);
  as_.Shrl(as_.rcx, int8_t{1});
  as_.Andl(as_.rcx, int32_t{0x1E});
  as_.Orl(as_.rdx, as_.rcx);
  // ecx = (eax << 6) & 0x80  -- DE bit 1 -> IDC bit 7
  as_.Movl(as_.rcx, as_.rax);
  as_.Shll(as_.rcx, int8_t{6});
  as_.Andl(as_.rcx, int32_t{0x80});
  as_.Orl(as_.rdx, as_.rcx);
  // or [rbp + offsetof(cpu.emulated_fpsr)], edx
  int32_t fpsr_off = offsetof(ThreadState, cpu.emulated_fpsr);
  as_.Orl({.base = as_.rbp, .disp = fpsr_off}, as_.rdx);
}

void LiteTranslator::ExitGeneratedCode(GuestAddr target) {
  StoreMappedRegs();
  EmitMxcsrToFpsrMirror();
  as_.Movq(as_.rax, target);
  EmitExitGeneratedCode(&as_, as_.rax);
}

void LiteTranslator::Svc(uint16_t imm) {
  UNUSED(imm);
  // Translate the syscall inline rather than bailing to the interpreter. A
  // success_=false bail would end the region BEFORE the SVC, mark the SVC PC
  // kInterpreted, and route every syscall through a dispatcher round-trip plus
  // an interpreter batch — costly on the hot path since real apps issue
  // syscalls constantly (futex, ioctl, binder, IO).
  //
  // RunGuestSyscall reads and writes the guest register file in ThreadState
  // directly (x8 = number, x0-x5 = args, x0 = result) and may run a guest
  // signal handler, so flush the mapped guest registers and mirror the FP
  // status first, exactly as a region exit does. EmitSyscall then stamps
  // insn_addr, calls RunGuestSyscall, and direct-dispatches to pc+4, so this
  // ends the region (like Branch). It does NOT exit to the SVC's own PC, which
  // is what made an earlier attempt loop forever.
  StoreMappedRegs();
  EmitMxcsrToFpsrMirror();
  is_region_end_reached_ = true;
  EmitSyscall(&as_, GetInsnAddr());
}

void LiteTranslator::EmitRecoveryExits() {
  // Each stub runs only after a fault, so it may use the capture-time state:
  // the mappings it stores never change once made, and the MXCSR mirror is
  // gated on the FP work done before the faulting access.
  bool fp_dirty = fp_dirty_;
  for (const auto& exit : recovery_exits_) {
    as_.Bind(exit.label);
    StoreMappedRegs(exit.modified);
    fp_dirty_ = exit.fp_dirty;
    EmitMxcsrToFpsrMirror();
    if (exit.interpret) {
      EmitInterpretInsn(&as_, exit.pc);
    } else {
      as_.Movq(as_.rax, exit.pc);
      EmitExitGeneratedCode(&as_, as_.rax);
    }
  }
  fp_dirty_ = fp_dirty;
  recovery_exits_.clear();
  for (const auto& fix : nan_sign_fixes_) {
    as_.Bind(fix.label);
    const int32_t v = VRegOffset(fix.v);
    // t1 = lanes equal to x86's default NaN (FP32 0xFFC00000, FP64 0xFFF8000000000000).
    as_.Pcmpeqd(fix.t1, fix.t1);
    if (fix.is_double) {
      as_.Psllq(fix.t1, int8_t{51});
      as_.Pcmpeqd(fix.t1, {.base = as_.rbp, .disp = v});
      as_.Pshufd(fix.t2, fix.t1, static_cast<int8_t>(0b10'11'00'01));  // both dwords of a lane must match
      as_.Pand(fix.t1, fix.t2);
      as_.Psllq(fix.t1, int8_t{63});
    } else {
      as_.Pslld(fix.t1, int8_t{22});
      as_.Pcmpeqd(fix.t1, {.base = as_.rbp, .disp = v});
      as_.Pslld(fix.t1, int8_t{31});
    }
    as_.Pandn(fix.t1, {.base = as_.rbp, .disp = v});  // their sign cleared: Arm's default NaN
    as_.Movdqu({.base = as_.rbp, .disp = v}, fix.t1);
    as_.Jmp(*fix.resume);
  }
  nan_sign_fixes_.clear();
}

void LiteTranslator::EmitRoundTiesAwayImpl(SimdRegister val,
                                           SimdRegister t,
                                           SimdRegister gate,
                                           SimdRegister tmp,
                                           Register gp,
                                           bool is_double,
                                           int lane_count) {
  // Round to nearest integer, ties away from zero, independent of host MXCSR
  // rounding mode and without raising IXC (ROUND imm=0x0B: RZ|SAE) or spurious
  // IDC on subnormals:
  //   1. Classify active subnormal lanes in integer domain, sanitize them to ±0.0
  //      before any FP instruction (so x86 never sets MXCSR.DE), and set FPSR.IDC
  //      iff FPCR.FZ == 1 and any active lane was subnormal.
  //   2. t = trunc(x)                      (ROUND imm=0x0B)
  //      gate = (|x| < 2^23 or 2^52)
  //      frac = (x & gate) - (t & gate)    (exact in all 4 rounding modes, no IOC on Inf)
  //      cmp = (|frac| > pred(0.5))        (integer compare: |frac| >= 0.5, zero FP flags)
  //      step = (1.0 & cmp) | (sign(t) & gate)
  //      result = t + step                 (exact integer add in all 4 rounding modes)
  const bool is_vector = (lane_count > 1);
  if (is_double) {
    as_.Movdqa(t, val);
    as_.Psllq(t, int8_t{1});
    as_.Psrlq(t, int8_t{1});
    as_.Movq(gp, static_cast<int64_t>(0x0010000000000000LL));
    as_.Movq(gate, gp);
    if (is_vector) as_.Pshufd(gate, gate, static_cast<int8_t>(0x44));
    as_.Pcmpgtq(gate, t);
    as_.Pxor(tmp, tmp);
    as_.Pcmpgtq(t, tmp);
    as_.Pand(gate, t);
    as_.Movdqa(tmp, gate);
    as_.Psllq(gate, int8_t{1});
    as_.Psrlq(gate, int8_t{1});
    as_.Pandn(gate, val);
    as_.Movdqa(val, gate);
    if (lane_count == 2) {
      as_.Pshufd(t, tmp, static_cast<int8_t>(0xEE));
      as_.Por(tmp, t);
    }
  } else {
    if (lane_count == 2) {
      as_.Movq(val, val);  // zero inactive upper lanes [2..3]
    }
    as_.Movdqa(t, val);
    as_.Pslld(t, int8_t{1});
    as_.Psrld(t, int8_t{1});
    as_.Movl(gp, int32_t{0x00800000});
    as_.Movd(gate, gp);
    if (is_vector) as_.Pshufd(gate, gate, static_cast<int8_t>(0x00));
    as_.Pcmpgtd(gate, t);
    as_.Pxor(tmp, tmp);
    as_.Pcmpgtd(t, tmp);
    as_.Pand(gate, t);
    as_.Movdqa(tmp, gate);
    as_.Pslld(gate, int8_t{1});
    as_.Psrld(gate, int8_t{1});
    as_.Pandn(gate, val);
    as_.Movdqa(val, gate);
    if (lane_count == 4) {
      as_.Pshufd(t, tmp, static_cast<int8_t>(0xEE));
      as_.Por(tmp, t);
    }
    if (lane_count >= 2) {
      as_.Pshufd(t, tmp, static_cast<int8_t>(0x55));
      as_.Por(tmp, t);
    }
  }
  const int32_t fpcr_off = static_cast<int32_t>(offsetof(ThreadState, cpu.cached_fpcr));
  const int32_t fpsr_off = static_cast<int32_t>(offsetof(ThreadState, cpu.emulated_fpsr));
  as_.Movl(gp, {.base = as_.rbp, .disp = fpcr_off});
  as_.Shrl(gp, int8_t{17});  // FPCR.FZ (bit 24) -> FPSR.IDC (bit 7 = 0x80)
  as_.Andl(gp, int32_t{1 << 7});
  as_.Movd(t, gp);
  as_.Pand(t, tmp);
  as_.Movd(gp, t);
  as_.Orl({.base = as_.rbp, .disp = fpsr_off}, gp);

  as_.Movdqa(t, val);
  if (is_double) {
    if (is_vector) {
      as_.Roundpd(t, t, int8_t{0x0B});
    } else {
      as_.Roundsd(t, t, int8_t{0x0B});
    }
    as_.Movdqa(tmp, val);
    as_.Psllq(tmp, int8_t{1});
    as_.Psrlq(tmp, int8_t{1});
    as_.Movq(gp, static_cast<int64_t>(0x4330000000000000LL));
    as_.Movq(gate, gp);
    if (is_vector) as_.Pshufd(gate, gate, static_cast<int8_t>(0x44));
    as_.Pcmpgtq(gate, tmp);
    as_.Movdqa(tmp, t);
    as_.Pand(tmp, gate);
    as_.Pand(val, gate);
    if (is_vector) {
      as_.Subpd(val, tmp);
    } else {
      as_.Subsd(val, tmp);
    }
    as_.Psllq(val, int8_t{1});
    as_.Psrlq(val, int8_t{1});
    as_.Movq(gp, static_cast<int64_t>(0x3FDFFFFFFFFFFFFFLL));
    as_.Movq(tmp, gp);
    if (is_vector) as_.Pshufd(tmp, tmp, static_cast<int8_t>(0x44));
    as_.Pcmpgtq(val, tmp);
    as_.Movq(gp, static_cast<int64_t>(0x3FF0000000000000LL));
    as_.Movq(tmp, gp);
    if (is_vector) as_.Pshufd(tmp, tmp, static_cast<int8_t>(0x44));
    as_.Pand(val, tmp);
    as_.Movdqa(tmp, t);
    as_.Psrlq(tmp, int8_t{63});
    as_.Psllq(tmp, int8_t{63});
    as_.Pand(tmp, gate);
    as_.Por(val, tmp);
    if (is_vector) {
      as_.Addpd(t, val);
    } else {
      as_.Addsd(t, val);
    }
  } else {
    if (is_vector) {
      as_.Roundps(t, t, int8_t{0x0B});
    } else {
      as_.Roundss(t, t, int8_t{0x0B});
    }
    as_.Movdqa(tmp, val);
    as_.Pslld(tmp, int8_t{1});
    as_.Psrld(tmp, int8_t{1});
    as_.Movl(gp, int32_t{0x4B000000});
    as_.Movd(gate, gp);
    if (is_vector) as_.Pshufd(gate, gate, static_cast<int8_t>(0x00));
    as_.Pcmpgtd(gate, tmp);
    as_.Movdqa(tmp, t);
    as_.Pand(tmp, gate);
    as_.Pand(val, gate);
    if (is_vector) {
      as_.Subps(val, tmp);
    } else {
      as_.Subss(val, tmp);
    }
    as_.Pslld(val, int8_t{1});
    as_.Psrld(val, int8_t{1});
    as_.Movl(gp, int32_t{0x3EFFFFFF});
    as_.Movd(tmp, gp);
    if (is_vector) as_.Pshufd(tmp, tmp, static_cast<int8_t>(0x00));
    as_.Pcmpgtd(val, tmp);
    as_.Movl(gp, int32_t{0x3F800000});
    as_.Movd(tmp, gp);
    if (is_vector) as_.Pshufd(tmp, tmp, static_cast<int8_t>(0x00));
    as_.Pand(val, tmp);
    as_.Movdqa(tmp, t);
    as_.Psrld(tmp, int8_t{31});
    as_.Pslld(tmp, int8_t{31});
    as_.Pand(tmp, gate);
    as_.Por(val, tmp);
    if (is_vector) {
      as_.Addps(t, val);
    } else {
      as_.Addss(t, val);
    }
  }
  as_.Movdqa(val, t);
}

void LiteTranslator::EmitFcvtaFlagsImpl(SimdRegister orig,
                                        SimdRegister val,
                                        SimdRegister t,
                                        SimdRegister gate,
                                        SimdRegister tmp,
                                        Register gp,
                                        bool is_double,
                                        bool is_unsigned,
                                        int int_bits,
                                        int lane_count) {
  const bool is_vector = (lane_count > 1);
  // Under FPCR.FZ=1, subnormal inputs are flushed to ±0.0 before conversion,
  // making their conversion to 0 exact (IDC already recorded in EmitRoundTiesAwayImpl).
  const int32_t fpcr_off = static_cast<int32_t>(offsetof(ThreadState, cpu.cached_fpcr));
  as_.Movl(gp, {.base = as_.rbp, .disp = fpcr_off});
  as_.Shll(gp, int8_t{7});
  as_.Sarl(gp, int8_t{31});  // 0xFFFFFFFF if FZ==1, else 0
  as_.Movd(tmp, gp);
  as_.Pshufd(tmp, tmp, static_cast<int8_t>(0x00));
  if (is_double) {
    as_.Movdqa(t, orig);
    as_.Psllq(t, int8_t{1});
    as_.Psrlq(t, int8_t{1});
    as_.Movq(gp, static_cast<int64_t>(0x0010000000000000LL));
    as_.Movq(gate, gp);
    if (is_vector) as_.Pshufd(gate, gate, static_cast<int8_t>(0x44));
    as_.Pcmpgtq(gate, t);
    as_.Pand(gate, tmp);
    as_.Pxor(tmp, tmp);
    as_.Pcmpgtq(t, tmp);
    as_.Pand(gate, t);
    as_.Psllq(gate, int8_t{1});
    as_.Psrlq(gate, int8_t{1});
    as_.Pandn(gate, orig);
    as_.Movdqa(orig, gate);
  } else {
    as_.Movdqa(t, orig);
    as_.Pslld(t, int8_t{1});
    as_.Psrld(t, int8_t{1});
    as_.Movl(gp, int32_t{0x00800000});
    as_.Movd(gate, gp);
    if (is_vector) as_.Pshufd(gate, gate, static_cast<int8_t>(0x00));
    as_.Pcmpgtd(gate, t);
    as_.Pand(gate, tmp);
    as_.Pxor(tmp, tmp);
    as_.Pcmpgtd(t, tmp);
    as_.Pand(gate, t);
    as_.Pslld(gate, int8_t{1});
    as_.Psrld(gate, int8_t{1});
    as_.Pandn(gate, orig);
    as_.Movdqa(orig, gate);
  }

  // Per-lane integer-domain IOC (out-of-range or NaN) and IXC (in-range fractional)
  // classification matching Arm ARM FPToFixed SatQ semantics, without touching MXCSR.
  if (is_double) {
    as_.Movdqa(t, val);
    as_.Psllq(t, int8_t{1});
    as_.Psrlq(t, int8_t{1});  // t = |val| bits
    if (!is_unsigned) {
      const int64_t hi = (int_bits == 64) ? 0x43E0000000000000LL : 0x41E0000000000000LL;
      as_.Movq(gp, hi);
      as_.Movq(tmp, gp);
      if (is_vector) as_.Pshufd(tmp, tmp, static_cast<int8_t>(0x44));
      as_.Movdqa(gate, t);
      as_.Pcmpgtq(gate, tmp);  // |val| > hi (includes Inf/NaN)
      as_.Pcmpeqq(tmp, val);   // val == +hi
      as_.Por(gate, tmp);      // gate = oob
    } else {
      const int64_t hi_m1 = (int_bits == 64) ? 0x43EFFFFFFFFFFFFFLL : 0x41EFFFFFFFFFFFFFLL;
      as_.Movq(gp, hi_m1);
      as_.Movq(tmp, gp);
      if (is_vector) as_.Pshufd(tmp, tmp, static_cast<int8_t>(0x44));
      as_.Movdqa(gate, t);
      as_.Pcmpgtq(gate, tmp);  // |val| >= hi (includes Inf/NaN)
      as_.Pxor(tmp, tmp);
      as_.Pcmpeqq(t, tmp);     // t = (|val| == 0)
      as_.Pcmpgtq(tmp, val);   // tmp = (val < 0 in signed int64, i.e. sign bit set)
      as_.Pandn(t, tmp);       // t = (~is_zero) & is_neg
      as_.Por(gate, t);        // gate = oob
    }
    as_.Pcmpeqq(orig, val);    // orig = (orig_bits == rounded_bits)
    as_.Por(orig, gate);       // orig = exact | oob
    as_.Pcmpeqd(t, t);         // all-1s
    as_.Pandn(orig, t);        // orig = in-range & inexact
    if (lane_count == 2) {
      as_.Pshufd(tmp, gate, static_cast<int8_t>(0xEE));
      as_.Por(gate, tmp);
      as_.Pshufd(tmp, orig, static_cast<int8_t>(0xEE));
      as_.Por(orig, tmp);
    }
  } else {
    as_.Movdqa(t, val);
    as_.Pslld(t, int8_t{1});
    as_.Psrld(t, int8_t{1});  // t = |val| bits
    if (!is_unsigned) {
      const int32_t hi = (int_bits == 64) ? 0x5F000000 : 0x4F000000;
      as_.Movl(gp, hi);
      as_.Movd(tmp, gp);
      if (is_vector) as_.Pshufd(tmp, tmp, static_cast<int8_t>(0x00));
      as_.Movdqa(gate, t);
      as_.Pcmpgtd(gate, tmp);  // |val| > hi (includes Inf/NaN)
      as_.Pcmpeqd(tmp, val);   // val == +hi
      as_.Por(gate, tmp);      // gate = oob
    } else {
      const int32_t hi_m1 = (int_bits == 64) ? 0x5F7FFFFF : 0x4F7FFFFF;
      as_.Movl(gp, hi_m1);
      as_.Movd(tmp, gp);
      if (is_vector) as_.Pshufd(tmp, tmp, static_cast<int8_t>(0x00));
      as_.Movdqa(gate, t);
      as_.Pcmpgtd(gate, tmp);  // |val| >= hi (includes Inf/NaN)
      as_.Pxor(tmp, tmp);
      as_.Pcmpeqd(t, tmp);     // t = (|val| == 0)
      as_.Movdqa(tmp, val);
      as_.Psrad(tmp, int8_t{31});  // tmp = sign bit broadcast
      as_.Pandn(t, tmp);       // t = (~is_zero) & is_neg
      as_.Por(gate, t);        // gate = oob
    }
    as_.Pcmpeqd(orig, val);    // orig = (orig_bits == rounded_bits)
    as_.Por(orig, gate);       // orig = exact | oob
    as_.Pcmpeqd(t, t);         // all-1s
    as_.Pandn(orig, t);        // orig = in-range & inexact
    if (lane_count == 4) {
      as_.Pshufd(tmp, gate, static_cast<int8_t>(0xEE));
      as_.Por(gate, tmp);
      as_.Pshufd(tmp, orig, static_cast<int8_t>(0xEE));
      as_.Por(orig, tmp);
    }
    if (lane_count >= 2) {
      as_.Pshufd(tmp, gate, static_cast<int8_t>(0x55));
      as_.Por(gate, tmp);
      as_.Pshufd(tmp, orig, static_cast<int8_t>(0x55));
      as_.Por(orig, tmp);
    }
  }
  const int32_t fpsr_off = static_cast<int32_t>(offsetof(ThreadState, cpu.emulated_fpsr));
  as_.Movd(gp, gate);
  as_.Andl(gp, int32_t{1});
  as_.Orl({.base = as_.rbp, .disp = fpsr_off}, gp);
  as_.Movd(gp, orig);
  as_.Andl(gp, int32_t{1 << 4});
  as_.Orl({.base = as_.rbp, .disp = fpsr_off}, gp);
}

void LiteTranslator::EmitRoundTiesAway(SimdRegister val, bool is_double, int lane_count) {
  SimdRegister t = AllocTempSimdReg();
  SimdRegister gate = AllocTempSimdReg();
  SimdRegister tmp = AllocTempSimdReg();
  Register gp = AllocTempReg();
  if (!success()) return;
  EmitRoundTiesAwayImpl(val, t, gate, tmp, gp, is_double, lane_count);
}

void LiteTranslator::EmitRoundTiesAwayForFcvta(SimdRegister val,
                                               bool is_double,
                                               bool is_unsigned,
                                               int int_bits,
                                               int lane_count) {
  SimdRegister orig = AllocTempSimdReg();
  SimdRegister t = AllocTempSimdReg();
  SimdRegister gate = AllocTempSimdReg();
  SimdRegister tmp = AllocTempSimdReg();
  Register gp = AllocTempReg();
  if (!success()) return;
  as_.Movdqa(orig, val);
  EmitRoundTiesAwayImpl(val, t, gate, tmp, gp, is_double, lane_count);
  EmitFcvtaFlagsImpl(orig, val, t, gate, tmp, gp, is_double, is_unsigned, int_bits, lane_count);
}

void LiteTranslator::FpNaNGuardSources(std::initializer_list<uint8_t> srcs,
                                       bool is_double,
                                       int lanes) {
  SimdRegister any = AllocTempSimdReg();
  SimdRegister x = AllocTempSimdReg();
  SimdRegister exp = AllocTempSimdReg();
  Register mask = AllocTempReg();
  if (!success()) return;
  // Integer NaN classification: abs(x) > exp_mask (FP32: 0x7F800000, FP64: 0x7FF0000000000000).
  // Never executes FP comparisons, so inactive SIMD lanes cannot raise MXCSR.IOC.
  as_.Pcmpeqd(exp, exp);
  if (is_double) {
    as_.Psrlq(exp, int8_t{53});
    as_.Psllq(exp, int8_t{52});
  } else {
    as_.Psrld(exp, int8_t{24});
    as_.Pslld(exp, int8_t{23});
  }
  bool first = true;
  for (uint8_t src : srcs) {
    SimdRegister dst = first ? any : x;
    LoadVReg(dst, src);
    if (is_double) {
      as_.Psllq(dst, int8_t{1});
      as_.Psrlq(dst, int8_t{1});
      as_.Pcmpgtq(dst, exp);
    } else {
      as_.Pslld(dst, int8_t{1});
      as_.Psrld(dst, int8_t{1});
      as_.Pcmpgtd(dst, exp);
    }
    if (!first) as_.Por(any, x);
    first = false;
  }
  if (is_double) {
    as_.Movmskpd(mask, any);
  } else {
    as_.Movmskps(mask, any);
  }
  as_.Testl(mask, (1 << lanes) - 1);
  Assembler::Label* exit = as_.MakeLabel();
  as_.Jcc(Assembler::Condition::kNotZero, *exit);
  recovery_exits_.push_back(
      {exit, GetInsnAddr(), ModifiedMappedRegs(), fp_dirty_, /*interpret=*/true});
  FreeTempRegs();
}

void LiteTranslator::FpNaNGuardResult(uint8_t rd, bool is_double) {
  FreeTempRegs();
  SimdRegister x = AllocTempSimdReg();
  SimdRegister t2 = AllocTempSimdReg();  // exp mask here, and scratch for the stub
  Register mask = AllocTempReg();
  if (!success()) return;
  LoadVReg(x, rd);
  as_.Pcmpeqd(t2, t2);
  if (is_double) {
    as_.Psrlq(t2, int8_t{53});
    as_.Psllq(t2, int8_t{52});
    as_.Psllq(x, int8_t{1});
    as_.Psrlq(x, int8_t{1});
    as_.Pcmpgtq(x, t2);
    as_.Movmskpd(mask, x);
  } else {
    as_.Psrld(t2, int8_t{24});
    as_.Pslld(t2, int8_t{23});
    as_.Pslld(x, int8_t{1});
    as_.Psrld(x, int8_t{1});
    as_.Pcmpgtd(x, t2);
    as_.Movmskps(mask, x);
  }
  as_.Testl(mask, mask);
  Assembler::Label* fix = as_.MakeLabel();
  Assembler::Label* resume = as_.MakeLabel();
  as_.Jcc(Assembler::Condition::kNotZero, *fix);
  as_.Bind(resume);
  nan_sign_fixes_.push_back({fix, resume, x, t2, rd, is_double});
}

void LiteTranslator::ExitRegion(GuestAddr target) {
  StoreMappedRegs();
  EmitMxcsrToFpsrMirror();
  if (params_.allow_dispatch) {
    EmitDirectDispatch(&as_, target, /* check_pending_signals */ true);
  } else {
    as_.Movq(as_.rax, target);
    EmitExitGeneratedCode(&as_, as_.rax);
  }
}

void LiteTranslator::EmitLoopHead(const LoopEntryState& state) {
  CHECK(loop_head_ == nullptr);
  for (unsigned i = 0; i < kNumGuestRegs; i++) {
    if (!state.mapped[i]) {
      continue;
    }
    // The first pass held all these mappings at once, at its end, with no
    // temps live, so the pool fits them here too.
    auto [mapped_reg, is_new_mapping] = GetMappedRegisterOrMap(i);
    CHECK(success());
    CHECK(is_new_mapping);
    int32_t offset = offsetof(ThreadState, cpu.x[0]) + i * 8;
    as_.Movq(mapped_reg, {.base = Assembler::rbp, .disp = offset});
    if (state.modified[i]) {
      gp_maintainer_.NoticeModified(i);
    }
  }
  fp_dirty_ = state.fp_dirty;
  loop_head_ = as_.MakeLabel();
  as_.Bind(loop_head_);
}

void LiteTranslator::ExitRegionOrLoop(GuestAddr target) {
  if (params_.allow_in_region_loops && target == start_pc_) {
    saw_self_back_edge_ = true;
    if (loop_head_ != nullptr && !mapped_after_loop_head_) {
      // Same check as the dispatch's (EmitDirectDispatch): with a signal
      // pending, fall through to the region exit, which returns to the
      // dispatcher to handle it.
      const int32_t offset = offsetof(ThreadState, pending_signals_status);
      as_.Cmpb({.base = Assembler::rbp, .disp = offset}, kPendingSignalsPresent);
      as_.Jcc(Condition::kNotEqual, *loop_head_);
    }
  }
  ExitRegion(target);
}

void LiteTranslator::ExitRegionIndirect(Register target) {
  StoreMappedRegs();
  // skip the mirror-spill scaffolding entirely when no
  // FP/SIMD work happened in this region (see EmitMxcsrToFpsrMirror comment).
  if (!fp_dirty_) {
    // Move target to rax directly; no spill needed.
    if (target != as_.rax) {
      as_.Movq(as_.rax, target);
    }
  } else {
    // Spill target across the mirror because EmitMxcsrToFpsrMirror clobbers
    // rax/rcx/rdx, and target may live in rcx or rdx (both in the allocator
    // pool). Allocate an extra 16-byte slot below rsp: lower 4 bytes for the
    // mirror's stmxcsr scratch (referenced via [rsp+0]), upper 8 bytes for
    // the spilled target. Restore rax with target's value, then restore rsp.
    as_.Subq(as_.rsp, int32_t{16});
    as_.Movq({.base = as_.rsp, .disp = 8}, target);
    EmitMxcsrToFpsrMirror();
    as_.Movq(as_.rax, {.base = as_.rsp, .disp = 8});
    as_.Addq(as_.rsp, int32_t{16});
  }
  if (params_.allow_dispatch) {
    EmitIndirectDispatch(&as_, as_.rax);
  } else {
    EmitExitGeneratedCode(&as_, as_.rax);
  }
}

//
// BranchCond: evaluate ARM64 condition code from stored NZCV flags.
//
// ARM64 NZCV flags are stored in ThreadState.cpu.flags as a uint16_t.
// On x86_64 host, the bit positions are:
//   N = bit 15 (CPUState::kFlagNegative)
//   Z = bit 14 (CPUState::kFlagZero)
//   C = bit 8  (CPUState::kFlagCarry)
//   V = bit 0  (CPUState::kFlagOverflow)
//
void LiteTranslator::BranchCond(Decoder::Condition cond, int32_t offset) {
  Assembler::Label* cont = as_.MakeLabel();

  // Jump over the branch-taken path (to cont) when the condition is not
  // satisfied. EmitJumpIfCondNotMet tests cpu.flags in memory directly.
  EmitJumpIfCondNotMet(cond, *cont);

  // forward branch extension with back-edge detection
  GuestAddr target = GetInsnAddr() + offset;
  if (offset <= 0) {
    // Backward branch (or self-loop): end region to prevent infinite loops.
    is_region_end_reached_ = true;
  }
  // Taken path: exit to the branch target, or loop to the region start.
  ExitRegionOrLoop(target);
  // Fall-through: continue translating if forward branch (is_region_end_reached_ not set).
  as_.Bind(cont);
}

//
// CCMP/CCMN: Conditional Compare.
// If condition is true: compare rn with rm (CMP or CMN) and set NZCV flags.
// If condition is false: set NZCV flags to the immediate nzcv value.
//
void LiteTranslator::ConditionalCompare(bool is_neg, bool is_64bit, Register rn, Register rm,
                                         Decoder::Condition cond, uint8_t nzcv) {
  // We need to evaluate the condition from the current flags, then either
  // do a CMP/CMN (updating flags) or set flags to the nzcv immediate.

  int32_t flags_offset = offsetof(ThreadState, cpu.flags);

  Assembler::Label* cond_false = as_.MakeLabel();
  Assembler::Label* done = as_.MakeLabel();

  // Evaluate condition — jump to cond_false if NOT met. Tests cpu.flags in
  // memory directly (shared with BranchCond / CSEL); flags_offset is still
  // used below to write the immediate-nzcv result on the false path.
  EmitJumpIfCondNotMet(cond, *cond_false);

  // Condition is true: perform CMP (is_neg=false) or CMN (is_neg=true).
  // CMN is non-destructive (it only sets NZCV from rn+rm), but x86 has no
  // non-destructive add, so the sum must go to a scratch register — never into
  // rn. With register mapping enabled, rn is the live x86 register for the
  // guest source register, so adding into it would silently corrupt that guest
  // register for the rest of the JIT region (CMP's Cmpq is genuinely
  // non-destructive, so only the CMN path is affected). ADD sets the same
  // EFLAGS regardless of where the result lands, so the scratch copy preserves
  // the flag semantics.
  if (is_64bit) {
    if (is_neg) {
      Register tmp_cmn = AllocTempReg();
      as_.Movq(tmp_cmn, rn);
      as_.Addq(tmp_cmn, rm);  // CMN: add into scratch, only flags matter
    } else {
      as_.Cmpq(rn, rm);  // CMP: subtract and check flags
    }
  } else {
    if (is_neg) {
      Register tmp_cmn = AllocTempReg();
      as_.Movl(tmp_cmn, rn);
      as_.Addl(tmp_cmn, rm);
    } else {
      as_.Cmpl(rn, rm);
    }
  }
  // Store the resulting x86 flags as ARM64 NZCV.
  EmitStoreArmNZCV(/*is_sub=*/!is_neg);
  as_.Jmp(*done);

  // Condition is false: set NZCV to the immediate value.
  as_.Bind(cond_false);
  {
    // ARM64 nzcv immediate: bit3=N, bit2=Z, bit1=C, bit0=V
    // Map to x86_64 flag positions: N=bit15, Z=bit14, C=bit8, V=bit0
    uint16_t flags_val = 0;
    if (nzcv & 0x8) flags_val |= CPUState::kFlagNegative;
    if (nzcv & 0x4) flags_val |= CPUState::kFlagZero;
    if (nzcv & 0x2) flags_val |= CPUState::kFlagCarry;
    if (nzcv & 0x1) flags_val |= CPUState::kFlagOverflow;
    Register imm_reg = AllocTempReg();
    as_.Movl(imm_reg, static_cast<int32_t>(flags_val));
    as_.Movw({.base = Assembler::rbp, .disp = flags_offset}, imm_reg);
  }
  as_.Bind(done);
}

}  // namespace berberis
