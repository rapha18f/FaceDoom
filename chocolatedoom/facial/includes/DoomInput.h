#ifndef DOOMINPUT_H
#define DOOMINPUT_H
#include <vector>
#include <opencv2/core.hpp>
#include <windows.h>

enum class GestureType {
    NONE,
    SMILE,
    MOVE_HEAD_LEFT,
    MOVE_HEAD_RIGHT,
    HEAD_LEFT,
    HEAD_RIGHT,
    HEAD_UP,
    HEAD_DOWN,
    LEFT_HAND,
    RIGHT_HAND,
    POUT,
    BOTH_HANDS,
};

bool IsHandPresent(const std::vector<cv::Point2f>& hand_lm);
bool IsSmiling(const std::vector<cv::Point2f>& lm);
bool IsPouting(const std::vector<cv::Point2f>& lm);
bool IsHeadTurnLeft(const std::vector<cv::Point2f>& lm);
bool IsHeadTurnRight(const std::vector<cv::Point2f>& lm);
bool IsHeadUp(const std::vector<cv::Point2f>& lm);
bool IsHeadDown(const std::vector<cv::Point2f>& lm);

// Priorizar as mãos
GestureType ProcessInputs(const std::vector<cv::Point2f>& face,
                          const std::vector<cv::Point2f>& left_hand,
                          const std::vector<cv::Point2f>& right_hand);

class DoomInput {
public:
    void SendKeyPress(WORD vkCode);
    void SendKey(WORD key, bool pressed);
    void SendCommand(GestureType gesture);
};

#endif