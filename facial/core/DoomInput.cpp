// facial/core/DoomInput.cpp

#include <windows.h>
#include <iostream>
#include "DoomInput.h"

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
            std::cout << "😊 Sorriso - ATIRANDO!" << std::endl;
            break;
            
        case GestureType::BLINK:
            SendKey('E', true);         // Usar/abrir porta
            SendKey('E', false);
            std::cout << "👀 Piscada - USANDO!" << std::endl;
            break;
            
        case GestureType::HEAD_LEFT:
            SendMouse(-30, 0);          // Olhar esquerda
            break;
            
        case GestureType::HEAD_RIGHT:
            SendMouse(30, 0);           // Olhar direita
            break;
            
        case GestureType::HEAD_UP:
            SendMouse(0, -20);          // Olhar cima
            break;
            
        case GestureType::HEAD_DOWN:
            SendMouse(0, 20);           // Olhar baixo
            break;
            
        case GestureType::EYEBROW_UP:
            SendKey('W', true);         // Andar frente
            break;
            
        case GestureType::EYEBROW_DOWN:
            SendKey('S', true);         // Andar trás
            break;
            
        default:
            break;
    }
}