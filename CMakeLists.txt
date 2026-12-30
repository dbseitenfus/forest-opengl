cmake_minimum_required(VERSION 3.10)
project(forest-opengl CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
    set(CMAKE_BUILD_TYPE Release)
endif()

set(OpenGL_GL_PREFERENCE GLVND)
find_package(OpenGL REQUIRED)
find_package(GLUT REQUIRED)

add_executable(forest-opengl src/main.cpp)
target_include_directories(forest-opengl PRIVATE ${GLUT_INCLUDE_DIR})
target_link_libraries(forest-opengl PRIVATE GLUT::GLUT OpenGL::GLU OpenGL::GL)

if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    target_compile_options(forest-opengl PRIVATE -Wall)
endif()
