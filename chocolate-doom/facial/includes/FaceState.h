#ifndef FACESTATE_H
#define FACESTATE_H

struct FaceState
{
    // Movimento
    bool forward = false;
    bool backward = false;

    // Rotação
    bool turnLeft = false;
    bool turnRight = false;

    // Strafe
    bool strafeLeft = false;
    bool strafeRight = false;

    // Modificadores
    bool strafeModifier = false;
    bool run = false;

    // Ações
    bool fire = false;
    bool use = false;
    bool automap = false;
    bool pause = false;

    // Troca de arma
    bool weaponNext = false;
};

#endif