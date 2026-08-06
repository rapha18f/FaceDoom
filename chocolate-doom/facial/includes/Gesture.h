#pragma once

#include "FaceState.h"
#include "FaceData.h"
class Gesture
{
public:

    FaceState Process(const FaceData& data);

private:

    int currentWeapon = 1;

    bool previousPout = false;
};