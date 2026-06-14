cmake_minimum_required(VERSION 3.15)
project(Lagrange
    VERSION 1.0
    LANGUAGES C
    DESCRIPTION "A OpenGL application that simulates the motion of a body in 3D space."
    HOMEPAGE_URL "https://github.com/emrainey/lagrange"
)

set(CMAKE_C_STANDARD 23)
set(CMAKE_C_STANDARD_REQUIRED ON)

# Find dependencies
# Find OpenGL natively as a framework on macOS first
find_package(OpenGL REQUIRED)
find_package(GLUT REQUIRED)

# Prefer Homebrew/Macports for other dependencies (like GLFW and JPEG)
set(CMAKE_FIND_FRAMEWORK LAST)
find_package(glfw3 CONFIG REQUIRED)
find_package(JPEG REQUIRED)

# Source files
set(SOURCES
    src/camera.c
    src/display.c
    src/init.c
    src/keyboard.c
    src/main.c
    src/movement.c
    src/physics.c
    src/utils.c
)

# Define executable
add_executable(lagrange ${SOURCES})

# Include directories
target_include_directories(lagrange PRIVATE
    src
    ${OPENGL_INCLUDE_DIR}
    ${JPEG_INCLUDE_DIRS}
)

# Silence OpenGL deprecation warnings on macOS
if(APPLE)
    target_compile_definitions(lagrange PRIVATE GL_SILENCE_DEPRECATION)
endif()

# Link libraries
target_link_libraries(lagrange PRIVATE
    OpenGL::GL
    OpenGL::GLU
    GLUT::GLUT
    glfw
    JPEG::JPEG
)

if(NOT WIN32)
    target_link_libraries(lagrange PRIVATE m)
endif()
