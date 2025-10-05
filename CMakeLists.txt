
cmake_minimum_required(VERSION 3.25)


project(
	  Raytracer
    VERSION 0.1.0
    LANGUAGES CXX C
)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED TRUE)
set(CMAKE_CXX_EXTENSIONS OFF) #



file(GLOB SOURCES
    "src/main.cpp"
    "src/vec3.cpp"
    "src/color.cpp"
    "src/ray.cpp"
    "src/sphere.cpp"
    "src/hittable.cpp"
    "src/hittable_list.cpp"
    "src/interval.cpp"
    "src/camera.cpp"
    "src/material.cpp"

)


 set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
 # set(CMAKE_BUILD_TYPE Release)
 set(CMAKE_BUILD_TYPE Debug)

 # add_definitions(-DTRACY_ENABLE)


add_executable(
    App 

    ${SOURCES}
    # tracy_external/TracyClient.cpp
)

target_include_directories(App PRIVATE inc)
