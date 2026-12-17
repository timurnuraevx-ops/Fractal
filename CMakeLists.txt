cmake_minimum_required(VERSION 3.28)
project(FractalExplorer LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)

include(FetchContent)

FetchContent_Declare(
    SFML
    GIT_REPOSITORY https://github.com/SFML/SFML.git
    GIT_TAG 3.1.0
    GIT_SHALLOW ON
    EXCLUDE_FROM_ALL
)

set(SFML_BUILD_NETWORK OFF CACHE BOOL "" FORCE)
set(SFML_BUILD_AUDIO OFF CACHE BOOL "" FORCE)

FetchContent_MakeAvailable(SFML)

add_executable(main src/main.cpp)

set(SOURCE_LIB
    src/Cell.cpp
    src/fractals/MandelbrotFractal.cpp
    src/FractalSpec.cpp
    src/fractals/BurnShipFractal.cpp
    src/fractals/Fractal.cpp
    src/fractals/JuliaFractal.cpp
    src/Renderer.cpp
    src/fractals/TricornFractal.cpp
    src/fractals/PhoenixFractal.cpp
    src/fractals/NovaFractal.cpp
)

add_library(fractal_functions STATIC ${SOURCE_LIB})
target_Link_libraries(main
    PRIVATE
    fractal_functions
    nlohmann_json::nlohmann_json
    SFML::Graphics
)

target_link_libraries(fractal_functions
    PUBLIC
    SFML::Graphics
)

target_include_directories(fractal_functions
    PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/includes
    ${CMAKE_CURRENT_SOURCE_DIR}/includes/fractals
)

find_package(nlohmann_json 3.2.0 REQUIRED)

configure_file(
    ${CMAKE_CURRENT_SOURCE_DIR}/config/config.json 
    ${CMAKE_CURRENT_BINARY_DIR}/config/config.json COPYONLY
    ${CMAKE_SOURCE_DIR}/src/frags/mandelbrot.frag
    COPYONLY
)
