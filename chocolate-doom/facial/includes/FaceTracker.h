#pragma once

#include <opencv2/core.hpp>
#include <opencv2/imgproc.hpp>
#include <opencv2/objdetect.hpp>
#include <opencv2/xobjdetect.hpp>
#include "FaceData.h"

class FaceTracker
{
private:
    cv::CascadeClassifier faceCascade;
    cv::CascadeClassifier eyeCascade;
    cv::CascadeClassifier smileCascade;

    float smoothX;
    float smoothY;

    bool headLeftState;
    bool headRightState;
    bool headUpState;
    bool headDownState;

    cv::Point2f lastFaceCenter;

public:
    FaceTracker();

    bool initialize();

    FaceData Process(const cv::Mat& frame);
};