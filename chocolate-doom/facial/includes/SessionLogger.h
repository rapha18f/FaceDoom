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

    void writeLine(const std::string& message);
};

#endif
