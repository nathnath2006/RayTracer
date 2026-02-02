cmake_minimum_required(VERSION 4.1)
project(RayTracer)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_PREFIX_PATH "/opt/homebrew")
find_package(SDL2 REQUIRED)

add_executable(RayTracer
        Rayapp.cpp
        main.cpp
        HandleRayTracing/HandleImage.h
        HandleRayTracing/HandleImage.cpp
        HandleRayTracing/Scene.h
        HandleRayTracing/Scene.cpp
        HandleRayTracing/CameraRay.h
        HandleRayTracing/CameraRay.cpp
        LinAlg/VectorCalc.h
        Camera/Camera.h
        Camera/Camera.cpp
        Objects/Object.h
        Objects/Object.cpp
        Objects/Sphere.h
        Objects/Sphere.cpp
        HandleRayTracing/light.h
        HandleRayTracing/light.cpp
        Objects/pointlight.cpp
        Objects/pointlight.h
)


target_link_libraries(RayTracer SDL2::SDL2)
