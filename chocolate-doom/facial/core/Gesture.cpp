#include "../includes/Gesture.h"

FaceState Gesture::Process(const FaceData& data)
{
    FaceState state;

    // ---------------------------------------------------------
    // Se não há rosto
    // ---------------------------------------------------------

    if (!data.faceFound)
    {
        return state;
    }

    // ---------------------------------------------------------
    // Movimento
    // ---------------------------------------------------------

    state.forward =
        data.headUp;

    state.backward =
        data.headDown;

    // ---------------------------------------------------------
    // Rotação
    // ---------------------------------------------------------

    state.turnLeft =
        data.headLeft;

    state.turnRight =
        data.headRight;

    // ---------------------------------------------------------
    // Strafe
    // ---------------------------------------------------------

    state.strafeLeft =
        data.faceLeftZone;

    state.strafeRight =
        data.faceRightZone;

    // ---------------------------------------------------------
    // Sorriso
    // ---------------------------------------------------------

    state.fire =
        data.smile;

    // ---------------------------------------------------------
    // Mãos
    // ---------------------------------------------------------

    state.use =
        data.rightHandOpen;

    state.automap =
        data.leftHandOpen;

    // ---------------------------------------------------------
    // Duas mãos
    // ---------------------------------------------------------

    state.pause =
        data.bothHandsOpen;

    // ---------------------------------------------------------
    // Run
    // ---------------------------------------------------------
    //
    // Conforme sua regra:
    // Run fica habilitado por padrão durante
    // Forward/Backward e Strafe.
    //

    state.run =
        state.forward ||
        state.backward ||
        state.strafeLeft ||
        state.strafeRight;

    // ---------------------------------------------------------
    // Troca de arma
    // ---------------------------------------------------------

    if (data.pout && !previousPout)
    {
        state.weaponNext = true;
    }

    previousPout =
        data.pout;

    return state;
}