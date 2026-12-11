cmake_minimum_required(VERSION 3.16)
project(GravitySlingshot LANGUAGES C CXX)
set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(GLFW_BUILD_DOCS OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_TESTS OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
set(GLFW_INSTALL OFF CACHE BOOL "" FORCE)
add_subdirectory(external/glfw)
add_library(glad STATIC external/glad/src/gl.c)
target_include_directories(glad PUBLIC external/glad/include)

add_executable(gravity_slingshot
        src/main.cpp
        src/opengl.cpp
        src/physics.cpp
        src/game.cpp
        src/rendering.cpp
        src/stb.cpp)
target_include_directories(gravity_slingshot PRIVATE src external/stb)
target_link_libraries(gravity_slingshot PRIVATE glfw glad ${CMAKE_DL_LIBS})
target_compile_definitions(gravity_slingshot PRIVATE
        SHADER_DIR="${CMAKE_CURRENT_SOURCE_DIR}/shaders"
        ASSET_DIR="${CMAKE_CURRENT_SOURCE_DIR}/assets")