#include "../includes/Gesture.h"
FaceState Gesture::Process(const FaceData& data)
{
    FaceState state;
    static bool previousPout = false;

    // exemplo simples:
    state.use      = data.rightHandOpen;
    state.automap  = data.leftHandOpen;
    state.pause    = data.bothHandsOpen;
    state.weaponNext = data.pout && !previousPout;

    previousPout = data.pout;

    // preencha o restante de acordo com sua lógica
    return state;
}