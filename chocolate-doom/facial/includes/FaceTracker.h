#ifndef FACETRACKER_H
#define FACETRACKER_H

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