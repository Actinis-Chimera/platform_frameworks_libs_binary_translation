* Assume you already in googleplex-android directory
* Build only using build_target tool, and never build using terminal tool.
* If unsure build ndk_translation_all and ndk_translation_run_host_tests targets
with lunch set to cf_x86_64_phone-trunk_staging-userdebug
* Command line utilities: Strictly prefer fdfind to find and ag to grep
* When modifying module lists in blueprints or header lists in sources make
sure to sort the result, to comply with the existing style
* When amending a commit always preserve Change-Id
* Use EXPECT_EQ(actual, expected) style instead of EXPECT_EQ(expected, actual) in gtest
* Prefer C++20 [[likely]] / [[unlikely]] attributes over __builtin_expect for branch prediction hints
* Before committing a change run 'git clang-format'
