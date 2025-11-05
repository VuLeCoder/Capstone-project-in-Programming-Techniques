cmake_minimum_required(VERSION 3.27)
project(cpp_code C)

set(CMAKE_C_STANDARD 11)

find_package(PkgConfig REQUIRED)
pkg_check_modules(GTK REQUIRED gtk+-3.0)
include_directories(${GTK_INCLUDE_DIRS})
link_directories(${GTK_LIBRARY_DIRS})
add_definitions(${GTK_CFLAGS_OTHER})
add_executable(cpp_code main.c)
target_link_libraries(cpp_code ${GTK_LIBRARIES})
message(STATUS "GTK include directories: ${GTK_INCLUDE_DIRS}")