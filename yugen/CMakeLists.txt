# CMakeList.txt : CMake project for Julie, include source and define
# project specific logic here.
#

# Add source to this project's executable.
cmake_minimum_required(VERSION 3.25)
project(yugen LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# 1. Core compiler library (shared between main executable and unit tests)
add_library(yugen_core STATIC
    src/driver/prelude.cpp
    src/lexer/lexer.cpp
)

# Allows clean includes like #include "lexer/lexer.hpp" from anywhere
target_include_directories(yugen_core PUBLIC src)

# 2. Main executable
add_executable(yugen src/driver/main.cpp)
target_link_libraries(yugen PRIVATE yugen_core)

# 3. Lexer unit test
#add_executable(lexer_test tests/unit/lexer_test.cpp)
#target_link_libraries(lexer_test PRIVATE julie_core)

# TODO: Add tests and install targets if needed.