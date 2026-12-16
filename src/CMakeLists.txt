
cmake_minimum_required(VERSION 3.21)
project(oslab LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin")

add_executable(oslab
    oslab.cpp

    tui/terminal.cpp
    tui/menu.cpp

    lab1/scheduler/scheduler.cpp
    lab1/view/view.cpp
    lab1/lab1.cpp

    lab2/allocator/allocator.cpp
    lab2/view/view.cpp
    lab2/lab2.cpp

    lab3/scheduler/scheduler.cpp
    lab3/view/view.cpp
    lab3/lab3.cpp
)

target_include_directories(oslab PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})
target_compile_options(oslab PRIVATE
    $<$<CONFIG:Debug>:   -g  -Wall -Wextra  -Werror>
    $<$<CONFIG:Release>: -O3 -flto -s -Wall -Wextra -Werror>
)
