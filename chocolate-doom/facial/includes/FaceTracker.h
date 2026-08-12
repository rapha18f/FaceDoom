#ifndef FACETRACKER_H
#define FACETRACKER_H
#include <opencv2/core.hpp>
#include <opencv2/imgproc.hpp>
#include <opencv2/objdetect.hpp>
#include <opencv2/xobjdetect.hpp>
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
    float smileConfidenceScore;  // Pontuação de confiança do sorriso (0.0 - 1.0)

    bool headLeftState;
    bool headRightState;
    bool headUpState;
    bool headDownState;

    cv::Point2f lastFaceCenter;
};

#endif