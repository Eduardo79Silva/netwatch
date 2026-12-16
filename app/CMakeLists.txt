cmake_minimum_required(VERSION 3.21)

add_executable(NetwatchApp src/main.cpp)

find_package(spdlog CONFIG REQUIRED)

target_compile_features(NetwatchApp PUBLIC cxx_std_20)

# target_link_libraries(NetwatchApp NetwatchLib)
