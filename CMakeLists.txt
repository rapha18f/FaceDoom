cmake_minimum_required(VERSION 3.20)
project(FaceDoom LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(OpenCV REQUIRED)

include_directories(
    ${CMAKE_CURRENT_SOURCE_DIR}/facial/includes
    ${OpenCV_INCLUDE_DIRS}
)

add_executable(FaceDoom
    facial/main.cpp
    facial/core/Camera.cpp
    facial/core/DoomInput.cpp
    facial/core/FaceTracker.cpp
    facial/core/Gesture.cpp
)

target_link_libraries(FaceDoom
    PRIVATE
    ${OpenCV_LIBS}
    user32  # Para input no Windows
)

set_target_properties(FaceDoom PROPERTIES
    CXX_STANDARD 17
    CXX_STANDARD_REQUIRED ON
)