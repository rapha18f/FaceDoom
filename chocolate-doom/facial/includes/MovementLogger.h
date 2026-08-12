#ifndef MOVEMENTLOGGER_H
#define MOVEMENTLOGGER_H

#include "FaceData.h"

#include <fstream>
#include <string>

class MovementLogger
{
public:

    explicit MovementLogger(
        const std::string& outputPath = "logs/FaceDoomMovements.txt"
    );

    void Update(const FaceData& data);

private:

    void LogEvent(const std::string& eventName);

    void TrackTransition(
        bool current,
        bool& previous,
        const std::string& eventName
    );

    std::ofstream output;

    bool previousFaceFound;
    bool previousHeadUp;
    bool previousHeadDown;
    bool previousHeadLeft;
    bool previousHeadRight;
    bool previousFaceLeftZone;
    bool previousFaceRightZone;
    bool previousSmile;
    bool previousPout;
    bool previousLeftHandOpen;
    bool previousRightHandOpen;
    bool previousBothHandsOpen;
};

#endif