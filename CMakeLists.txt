# Versions
cmake_minimum_required(VERSION 3.24)
project(Black-Hole LANGUAGES CXX C VERSION 1.0.0)

# C++ Standard and Extensions
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED TRUE)
set(CMAKE_CXX_EXTENSIONS OFF)

# Define Common Paths
set(SOURCE_DIRECTORY   ${PROJECT_SOURCE_DIR}/src)
set(INCLUDE_DIRECTORY  ${PROJECT_SOURCE_DIR}/include)
set(EXTERNAL_DIRECTORY ${PROJECT_SOURCE_DIR}/external)
set(INSTALL_DIRECTORY  ${PROJECT_SOURCE_DIR}/install)

# Source Files
file(GLOB_RECURSE SOURCES
    ${SOURCE_DIRECTORY}/*.c
    ${SOURCE_DIRECTORY}/*.cpp
)

# Set Output Directory
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${INSTALL_DIRECTORY}/$<CONFIG>)

# Add Executable
add_executable(${PROJECT_NAME} ${SOURCES})

# Include Directories
target_include_directories(${PROJECT_NAME} PRIVATE ${INCLUDE_DIRECTORY})

# External Libraries
add_subdirectory(${EXTERNAL_DIRECTORY}/glad)
add_subdirectory(${EXTERNAL_DIRECTORY}/glfw)
add_subdirectory(${EXTERNAL_DIRECTORY}/glm)

# Link Libraries
target_link_libraries(${PROJECT_NAME} PRIVATE
    glad
    glfw
    glm

    opengl32
    user32
    gdi32
    shell32
)

# Copy Shaders
set(SHADER_SOURCE_DIR ${PROJECT_SOURCE_DIR}/shaders)
set(SHADER_DEST_DIR   ${CMAKE_RUNTIME_OUTPUT_DIRECTORY}/shaders)

add_custom_command(
    TARGET ${PROJECT_NAME} 
    POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
        ${SHADER_SOURCE_DIR} 
        ${SHADER_DEST_DIR}
)