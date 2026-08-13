#ifndef FACESTATE_H
#define FACESTATE_H

struct FaceState {
    bool forward = false;
    bool backward = false;
    bool turnLeft = false;
    bool turnRight = false;
    bool strafeLeft = false;
    bool strafeRight = false;
    bool fire = false;
    bool run = false;
    bool use = false;
    bool automap = false;
    bool pause = false;
    bool weaponNext = false;
};

#endif