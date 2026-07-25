cmake_minimum_required(VERSION 3.20)

project(FaceDoom LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)

find_package(OpenCV REQUIRED)

include_directories(
    facial/includes
)

add_executable(FaceDoom
    facial/main.cpp
    facial/core/Camera.cpp
    facial/core/FaceTracker.cpp
    facial/core/Gesture.cpp
    facial/core/DoomInput.cpp
)

target_link_libraries(FaceDoom
    PRIVATE
    ${OpenCV_LIBS}
)