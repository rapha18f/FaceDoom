#ifndef CAMERA_H
#define CAMERA_H

#include <opencv2/opencv.hpp>

class Camera {
private:
    cv::VideoCapture cap;
    bool isOpen;
    
public:
    Camera();
    ~Camera();
    
    bool open(int device = 0);
    void close();
    bool isOpened() const;
    cv::Mat capture();
    void setResolution(int width, int height);
};

#endif