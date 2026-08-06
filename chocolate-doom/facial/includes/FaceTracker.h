#pragma once

#include <opencv2/opencv.hpp>
#include "FaceData.h"
class FaceTracker
{
public:

    FaceTracker();

    bool initialize();

    FaceData Process(const cv::Mat& frame);

private:

    cv::CascadeClassifier faceCascade;
    cv::CascadeClassifier eyeCascade;
    cv::CascadeClassifier smileCascade;
};