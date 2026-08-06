#pragma once

#include "FaceState.h"

class Gesture
{
public:

    int Process(const FaceData& data);

private:

    int currentWeapon = 1;

    bool previousPout = false;
};