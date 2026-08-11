#ifndef GESTURE_H
#define GESTURE_H

#include "FaceData.h"
#include "FaceState.h"
class Gesture {
public:
    FaceState Process(const FaceData& data);
};

#endif