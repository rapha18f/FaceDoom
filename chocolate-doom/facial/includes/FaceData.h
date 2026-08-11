#ifndef FACEDATA_H
#define FACEDATA_H

struct FaceData {
    bool faceFound = false;
    bool headLeft = false;
    bool headRight = false;
    bool headUp = false;
    bool headDown = false;
    bool faceLeftZone = false;
    bool faceRightZone = false;
    bool smile = false;
    bool pout = false;
    bool rightHandOpen = false;
    bool leftHandOpen = false;
    bool bothHandsOpen = false;
};

#endif