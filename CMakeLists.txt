cmake_minimum_required(VERSION 3.20)
project(FaceDoom LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)

find_package(OpenCV REQUIRED)

# Adicionar módulos extras do OpenCV
find_package(OpenCV REQUIRED COMPONENTS core imgproc objdetect videoio highgui)

include_directories(
    facial/includes
    ${OpenCV_INCLUDE_DIRS}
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

# Para Windows, adicionar bibliotecas de input
if(WIN32)
    target_link_libraries(FaceDoom PRIVATE user32)
endif()