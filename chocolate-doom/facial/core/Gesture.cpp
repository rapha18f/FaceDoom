#include "../includes/Gesture.h"

FaceState Gesture::Process(const FaceData& data)
{
    FaceState state;

    if (!data.faceFound) {
        return state;
    }

    // Ambas as Mãos = Pause
    if (data.bothHandsOpen) {
        state.pause = true;
        return state;
    }

    // Movimentos
    state.forward   = data.headUp;
    state.backward  = data.headDown;
    state.turnLeft  = data.headLeft;
    state.turnRight = data.headRight;

    if (state.forward || state.backward || state.turnLeft || state.turnRight) {
        state.run = true;
    }

    // Strafe
    state.strafeLeft  = data.faceLeftZone;
    state.strafeRight = data.faceRightZone;

    // Tiro
    state.fire = data.smile;

    // Ações de Mão Individual
    state.use = data.rightHandOpen && !data.leftHandOpen;
    state.automap = data.leftHandOpen && !data.rightHandOpen;

    // Biquinho
    state.weaponNext = data.pout;

    return state;
}