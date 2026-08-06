#ifndef FACESTATE_H
#define FACESTATE_H

struct FaceState {
    bool faceFound = false;
    bool smile = false;
    bool pout = false;
    bool headTurnLeft = false;
    bool headTurnRight = false;
    bool headUp = false;
    bool headDown = false;
};

#endif