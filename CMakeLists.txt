cmake_minimum_required(VERSION 3.16)
project(linked_list LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_library(linked_list STATIC src/linked_list.cpp)
target_include_directories(linked_list PUBLIC include)

if(MSVC)
  target_compile_options(linked_list PRIVATE /W4)
else()
  target_compile_options(linked_list PRIVATE -Wall -Wextra -Wpedantic)
endif()

enable_testing()
add_subdirectory(tests)