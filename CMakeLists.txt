cmake_minimum_required(VERSION 3.16)

project(Minesweeper VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Find SFML 3
find_package(SFML 3 REQUIRED COMPONENTS Graphics Window System)

# Source files
FILE(
    GLOB
    SOURCES
    "src/main.cpp"
    "src/board.cpp"
    "src/square.cpp"
    "src/resource.cpp"
)

# Compile executable
add_executable(app ${SOURCES})

# Link executable to SFML 3
target_link_libraries(app PRIVATE
    SFML::Graphics
    SFML::Window
    SFML::System
)