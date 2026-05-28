cmake_minimum_required(VERSION 3.15)
project(dumpertputinehrtebro LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Build as a DLL (shared library)
add_library(${PROJECT_NAME} SHARED main.cpp)

# Link Psapi for GetModuleInformation
target_link_libraries(${PROJECT_NAME} PRIVATE Psapi)

# x64 output
set_target_properties(${PROJECT_NAME} PROPERTIES
    OUTPUT_NAME "dumpertputinehrtebro"
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin"
    LIBRARY_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin"
    ARCHIVE_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/lib"
)
