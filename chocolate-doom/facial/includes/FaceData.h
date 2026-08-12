#ifndef FACEDATA_H
#define FACEDATA_H

struct FaceData
{
    // Rosto
    bool faceFound = false;

    // Cabeça
    bool headUp = false;
    bool headDown = false;
    bool headLeft = false;
    bool headRight = false;

    // Posição do rosto na tela
    bool faceLeftZone = false;
    bool faceRightZone = false;

    // Expressões
    bool smile = false;
    float smileConfidence = 0.0f;
    bool pout = false;

    // Mãos
    bool leftHandOpen = false;
    bool rightHandOpen = false;

    // Duas mãos
    bool bothHandsOpen = false;
};

#endif