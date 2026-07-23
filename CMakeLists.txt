cmake_minimum_required(VERSION 3.20)

project(FacialDoom93 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)

find_package(OpenCV REQUIRED)

include_directories(
    facial/includes
)

add_executable(FacialDoom93
    facial/core/Camera.cpp
    facial/core/FaceTracker.cpp
    facial/core/Gesture.cpp
    facial/core/DoomInput.cpp
)

target_link_libraries(FacialDoom93
    PRIVATE
    ${OpenCV_LIBS}
)