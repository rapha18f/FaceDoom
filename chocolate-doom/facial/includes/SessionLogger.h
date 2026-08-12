#ifndef SESSIONLOGGER_H
#define SESSIONLOGGER_H

#include <chrono>
#include <fstream>
#include <iostream>
#include <map>
#include <string>
#include <vector>

#include "FaceData.h"
#include "FaceState.h"

class SessionLogger {
public:
    explicit SessionLogger(const std::string& filePath = "face_doom_session.txt");
    ~SessionLogger();

    void start();
    void recordFrame(const FaceData& data);
    void recordGesture(const FaceState& state);
    void finish();

private:
    std::string filePath_;
    std::ofstream logFile_;
    std::chrono::steady_clock::time_point startTime_;
    std::chrono::steady_clock::time_point lastFrameTime_;
    bool started_;
    long long totalFrames_;
    std::map<std::string, int> gestureTriggeredCounts_;
    std::map<std::string, int> gestureActiveFrames_;
    FaceState previousState_;
    bool hasPreviousState_;

    bool previousFaceFound_;
    bool previousHeadUp_;
    bool previousHeadDown_;
    bool previousHeadLeft_;
    bool previousHeadRight_;
    bool previousFaceLeftZone_;
    bool previousFaceRightZone_;
    bool previousSmile_;
    bool previousPout_;
    bool previousLeftHandOpen_;
    bool previousRightHandOpen_;
    bool previousBothHandsOpen_;

    void writeLine(const std::string& message);
    void logEvent(const std::string& eventName);
    void trackTransition(bool current, bool& previous, const std::string& eventName);
};

#endif
