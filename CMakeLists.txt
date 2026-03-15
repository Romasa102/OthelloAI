cmake_minimum_required(VERSION 3.10.0)
project(OthelloAI VERSION 0.1.0 LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

find_package(Curses REQUIRED)

add_executable(OthelloAI src/main.cpp src/Board.cpp src/AI.cpp)
target_include_directories(OthelloAI PRIVATE include/)
target_link_libraries(OthelloAI PRIVATE ${CURSES_LIBRARIES})