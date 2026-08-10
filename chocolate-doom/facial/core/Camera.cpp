#include "../includes/Camera.h"

#include <iostream>

Camera::Camera()
    : isOpen(false)
{
}

Camera::~Camera()
{
    close();
}

bool Camera::open(int device)
{
    cap.open(device);

    if (!cap.isOpened())
    {
        std::cerr
            << "[Camera] Erro ao abrir webcam.\n";

        return false;
    }

    isOpen = true;

    setResolution(
        960,
        720
    );

    return true;
}

void Camera::close()
{
    if (isOpen)
    {
        cap.release();
        isOpen = false;
    }
}

bool Camera::isOpened() const
{
    return isOpen;
}

cv::Mat Camera::capture()
{
    cv::Mat frame;

    if (!isOpen)
        return frame;

    cap >> frame;

    if (frame.empty())
        return frame;

    cv::flip(
        frame,
        frame,
        1
    );

    return frame;
}

void Camera::setResolution(
    int width,
    int height)
{
    if (!isOpen)
        return;

    cap.set(
        cv::CAP_PROP_FRAME_WIDTH,
        width
    );

    cap.set(
        cv::CAP_PROP_FRAME_HEIGHT,
        height
    );
}