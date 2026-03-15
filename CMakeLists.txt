cmake_minimum_required(VERSION 3.10.0)
project(OthelloAI VERSION 0.1.0 LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

find_package(SFML 3.0 COMPONENTS Graphics Window System REQUIRED)

add_executable(OthelloAI src/main.cpp src/Board.cpp src/AI.cpp)
target_include_directories(OthelloAI PRIVATE include/)
target_link_libraries(OthelloAI PRIVATE SFML::Graphics SFML::Window SFML::System)