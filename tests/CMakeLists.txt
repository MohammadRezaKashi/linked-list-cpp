include(FetchContent)

FetchContent_Declare(
  googletest
  URL https://github.com/google/googletest/archive/refs/tags/v1.14.0.zip
)
# Needed on Windows/MSVC so gtest uses the same runtime as your code
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

add_executable(linked_list_test linked_list_test.cpp)
target_link_libraries(linked_list_test PRIVATE linked_list GTest::gtest_main)

include(GoogleTest)
gtest_discover_tests(linked_list_test)