cmake_minimum_required(VERSION 3.21)
project(Netwatch
        VERSION 1.0
        LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# add_subdirectory(netwatch)
add_subdirectory(app)

enable_testing()

# add_subdirectory(tests)

target_compile_options(NetwatchApp PRIVATE
  $<$<CXX_COMPILER_ID:GNU,Clang>:-Wall -Wextra -Wpedantic -std=c++20 -DDEBUG>
  $<$<CXX_COMPILER_ID:MSVC>:/W4>
)



