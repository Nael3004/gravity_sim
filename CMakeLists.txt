cmake_minimum_required(VERSION 3.16)
project(grav_sim)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
add_compile_options(-Wall -Wextra)

if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
    set(CMAKE_BUILD_TYPE Release CACHE STRING "Build type" FORCE)
endif()

find_package(Eigen3 REQUIRED NO_MODULE)

add_library(physics STATIC
    src/sim.cpp src/direct_sum.cpp src/leapfrog.cpp src/semi_implicit.cpp)
target_include_directories(physics PUBLIC src)
target_link_libraries(physics PUBLIC Eigen3::Eigen)
target_compile_options(physics PRIVATE -Wall -Wextra)

enable_testing()
add_executable(physics_tests tests/phys_tests.cpp)
target_link_libraries(physics_tests PRIVATE physics)
add_test(NAME physics COMMAND physics_tests)

find_package(OpenGL REQUIRED)
find_package(glfw3 REQUIRED)

include(FetchContent)
FetchContent_Declare(glm
    GIT_REPOSITORY https://github.com/g-truc/glm.git
    GIT_TAG 1.0.1
    GIT_SHALLOW TRUE
    GIT_PROGRESS TRUE)
FetchContent_MakeAvailable(glm)

add_executable(gravity_sim
    src/main.cpp
    src/sim.cpp
    src/renderer.cpp
    src/glad.c
    src/direct_sum.cpp
    src/leapfrog.cpp
    src/semi_implicit.cpp
    src/shader.cpp
    src/camera.cpp
    src/scene.cpp
)

target_include_directories(gravity_sim PRIVATE src)
target_include_directories(gravity_sim PRIVATE include)
target_compile_definitions(gravity_sim PRIVATE SHADER_DIR="${CMAKE_SOURCE_DIR}/shaders")

target_link_libraries(gravity_sim
    Eigen3::Eigen
    OpenGL::GL
    glfw
)