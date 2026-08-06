#include "includes/FaceTracker.h"
#include "includes/DoomInput.h"
#include "includes/Gesture.h"
#include "includes/FaceState.h"
#include "includes/FaceData.h"
#include <opencv2/opencv.hpp>
#include <iostream>
#include <thread>
#include <chrono>

static bool DetectHand(const cv::Mat& frame, bool leftSide)
{
    cv::Mat hsv, mask;
    cv::cvtColor(frame, hsv, cv::COLOR_BGR2HSV);

    cv::inRange(hsv,
                cv::Scalar(0, 30, 60),
                cv::Scalar(20, 255, 255),
                mask);

    cv::erode(mask, mask, cv::Mat(), cv::Point(-1, -1), 1);
    cv::dilate(mask, mask, cv::Mat(), cv::Point(-1, -1), 2);

    std::vector<std::vector<cv::Point>> contours;
    cv::findContours(mask, contours, cv::RETR_EXTERNAL, cv::CHAIN_APPROX_SIMPLE);

    for (auto& c : contours) {
        cv::Rect r = cv::boundingRect(c);
        if (r.area() < 2000) continue;
        bool isLeft = (r.x + r.width / 2) < frame.cols / 2;
        if (leftSide == isLeft) return true;
    }

    return false;
}

static GestureType MapFaceStateToGesture(const FaceData& state)
{
    if (!state.faceFound)
        return GestureType::NONE;

    if (state.smile)
        return GestureType::SMILE;

    if (state.pout)
        return GestureType::POUT;

    if (state.headLeft)
        return GestureType::HEAD_LEFT;

    if (state.headRight)
        return GestureType::HEAD_RIGHT;

    if (state.headUp)
        return GestureType::HEAD_UP;

    if (state.headDown)
        return GestureType::HEAD_DOWN;

    return GestureType::NONE;
}

int main()
{
    cv::VideoCapture cap(0);
    if (!cap.isOpened()) {
        std::cerr << "Erro ao abrir camera\n";
        return 1;
    }

    FaceTracker tracker;
    if (!tracker.initialize()) {
        std::cerr << "Falha ao carregar cascades\n";
        return 1;
    }

    DoomInput doom;
    cv::Mat frame;
    const int target_fps = 30;
    const auto frame_delay = std::chrono::milliseconds(1000 / target_fps);

    while (true) {
        auto start = std::chrono::steady_clock::now();

        cap >> frame;
        if (frame.empty()) break;

        auto faceState = tracker.Process(frame);
        bool leftHand = DetectHand(frame, true);
        bool rightHand = DetectHand(frame, false);

        GestureType gesture = GestureType::NONE;
        if (leftHand && rightHand)
            gesture = GestureType::BOTH_HANDS;
        else if (leftHand)
            gesture = GestureType::LEFT_HAND;
        else if (rightHand)
            gesture = GestureType::RIGHT_HAND;
        else
            gesture = MapFaceStateToGesture(faceState);

        doom.SendCommand(gesture);

        cv::imshow("FaceDoom", frame);
        if (cv::waitKey(1) == 27) break;

        auto elapsed = std::chrono::steady_clock::now() - start;
        if (elapsed < frame_delay)
            std::this_thread::sleep_for(frame_delay - elapsed);
    }

    return 0;
}