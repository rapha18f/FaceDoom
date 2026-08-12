#ifndef SESSIONLOGGER_H
#define SESSIONLOGGER_H

#include <string>
#include <fstream>
#include <chrono>
#include "FaceData.h"
#include "FaceState.h"

class SessionLogger
{
public:
    SessionLogger(const std::string& filename = "face_doom_session.txt");
    ~SessionLogger();

    void StartSession();
    void LogFrame(int frameNumber, const FaceData& data, const FaceState& state);
    void EndSession();

private:
    std::string filename;
    std::ofstream logFile;
    std::chrono::steady_clock::time_point sessionStart;
    
    // Estatísticas
    int totalFrames;
    int totalFire;
    int totalForward;
    int totalBackward;
    int totalTurnLeft;
    int totalTurnRight;
    int totalStrafeLeft;
    int totalStrafeRight;
    int totalRun;
    int totalUse;
    int totalAutomap;
    int totalWeaponNext;
    int totalPause;

    void LogHeader();
    void LogFooter();
};

#endif
