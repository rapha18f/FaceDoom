#ifndef FACETRACKER_H
#define FACETRACKER_H
#include <opencv2/core.hpp>
#include <opencv2/imgproc.hpp>
#include <opencv2/objdetect.hpp>
#include <opencv2/xobjdetect.hpp>
<<<<<<< HEAD
#include <opencv2/opencv.hpp>
=======
>>>>>>> 7a3eebb6586ac01bec61d33c3925387ac5207a8a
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

    float smoothX;
    float smoothY;

    int smilePositiveFrames;
    int smileNegativeFrames;
    bool smileConfirmed;

    bool headLeftState;
    bool headRightState;
    bool headUpState;
    bool headDownState;

    cv::Point2f lastFaceCenter;
};

#endif