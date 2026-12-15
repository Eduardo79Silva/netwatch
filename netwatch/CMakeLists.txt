cmake_minimum_required(VERSION 3.21)

add_library(NetwatchLib
)

target_include_directories(NetwatchLib PUBLIC
  ${CMAKE_CURRENT_SOURCE_DIR}/include
)

target_compile_features(NetwatchLib PUBLIC cxx_std_20)
