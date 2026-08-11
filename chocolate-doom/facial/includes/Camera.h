#ifndef CAMERA_H
#define CAMERA_H

#include <opencv5/opencv2/videoio.hpp>

class Camera {
public:
    Camera();
    ~Camera();

    bool open(int index);
    void close();
    cv::Mat capture();
    bool isOpened() const;
    void setResolution(int width, int height);

private:
    cv::VideoCapture cap;
    bool isOpen;
};

#endif