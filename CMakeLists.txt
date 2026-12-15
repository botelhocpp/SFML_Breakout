# Copyright (c) 2024 AccessHub
# All rights reserved

cmake_minimum_required(VERSION 3.28)
project(CMakeSFMLProject LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)

find_package(SFML 3.1 REQUIRED COMPONENTS Graphics Window System)

add_executable(breakout
    src/Main.cpp
    src/Renderer.cpp
    src/Player.cpp
    src/Ball.cpp
    src/Game.cpp
)

target_link_libraries(breakout PRIVATE
    SFML::Graphics
    SFML::Window
    SFML::System
)

target_include_directories(breakout PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)

set_property(DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR} PROPERTY VS_STARTUP_PROJECT breakout)

add_custom_command(TARGET breakout POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
            "${CMAKE_SOURCE_DIR}/assets"
            "$<TARGET_FILE_DIR:breakout>/assets"
)
