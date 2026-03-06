cmake_minimum_required(VERSION 3.12)

project(
    circular_buffer
	VERSION 1.0
    LANGUAGES CXX
	DESCRIPTION "Labwork6 Circular_Buffer"
)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

include_directories(lib)
add_subdirectory(bin)

target_compile_options(${PROJECT_NAME} PRIVATE -Wall -Wextra -O2)

enable_testing()
add_subdirectory(tests)

# Do not add or modify anything below this line
include(tests/coverage.cmake)
