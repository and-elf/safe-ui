# Tests target
add_executable(safe_ui_tests test_param.cpp)
# Prefer imported targets from find_package, otherwise fall back to plain library names
if (TARGET GTest::gtest_main)
	target_link_libraries(safe_ui_tests PRIVATE GTest::gtest_main safe_ui)
elseif (TARGET gtest_main)
	target_link_libraries(safe_ui_tests PRIVATE gtest_main gtest safe_ui)
else()
	target_link_libraries(safe_ui_tests PRIVATE gtest_main safe_ui)
endif()
# GoogleTest requires C++14 or newer in many system installations; compile the tests with C++14
if (CMAKE_VERSION VERSION_GREATER_EQUAL "3.1")
	target_compile_features(safe_ui_tests PRIVATE cxx_std_14)
else()
	target_compile_options(safe_ui_tests PRIVATE -std=gnu++14)
endif()
add_test(NAME safe_ui_tests COMMAND safe_ui_tests)

find_package(Threads REQUIRED)
target_link_libraries(safe_ui_tests PRIVATE Threads::Threads)
