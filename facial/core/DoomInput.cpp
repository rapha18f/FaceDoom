// facial/core/DoomInput.cpp
#include "..\include\DoomInput.h"

void DoomInput::SendKey(int key, bool pressed) {
    // Simula pressionamento de tecla para o Doom
    INPUT input = {0};
    input.type = INPUT_KEYBOARD;
    input.ki.wVk = key;
    input.ki.dwFlags = pressed ? 0 : KEYEVENTF_KEYUP;
    SendInput(1, &input, sizeof(INPUT));
}

void DoomInput::SendMouse(int dx, int dy) {
    // Simula movimento do mouse
    INPUT input = {0};
    input.type = INPUT_MOUSE;
    input.mi.dx = dx;
    input.mi.dy = dy;
    input.mi.dwFlags = MOUSEEVENTF_MOVE;
    SendInput(1, &input, sizeof(INPUT));
}

void DoomInput::SendCommand(GestureType gesture) {
    switch(gesture) {
        case GestureType::SMILE:
            SendKey(VK_CONTROL, true);  // Atirar
            SendKey(VK_CONTROL, false);
            break;
        case GestureType::BLINK:
            SendKey('E', true);  // Usar/abrir porta
            SendKey('E', false);
            break;
        case GestureType::HEAD_LEFT:
            SendMouse(-20, 0);  // Olhar para esquerda
            break;
        case GestureType::HEAD_RIGHT:
            SendMouse(20, 0);   // Olhar para direita
            break;
        case GestureType::HEAD_UP:
            SendMouse(0, -10);  // Olhar para cima
            break;
        case GestureType::HEAD_DOWN:
            SendMouse(0, 10);   // Olhar para baixo
            break;
        case GestureType::EYEBROWS_UP:
            SendKey('W', true); // Andar para frente
            break;
        case GestureType::EYEBROWS_DOWN:
            SendKey('S', true); // Andar para trás
            break;
        default:
            break;
    }
}