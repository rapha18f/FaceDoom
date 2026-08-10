#ifndef GESTURE_H
#define GESTURE_H

#include "FaceData.h"
#include "FaceState.h"

class Gesture
{
public:

    FaceState Process(const FaceData& data);

private:

    bool previousPout = false;
    bool previousLeftHand = false;
    bool previousRightHand = false;
    bool previousBothHands = false;
};

#endif