// facial/core/DoomInput.cpp

#include "../includes/DoomInput.h"

#include <windows.h>
#include <iostream>
//fbedbdf
void DoomInput::SendKeyPress(WORD vkCode)
{
    INPUT input = {};
    input.type = INPUT_KEYBOARD;
    input.ki.wVk = vkCode;

    SendInput(1, &input, sizeof(INPUT));

    input.ki.dwFlags = KEYEVENTF_KEYUP;
    SendInput(1, &input, sizeof(INPUT));
}
 
void DoomInput::SendKey(WORD key, bool pressed)
{
    INPUT input = {};
    input.type = INPUT_KEYBOARD;
    input.ki.wVk = key;
    input.ki.dwFlags = pressed ? 0 : KEYEVENTF_KEYUP;

    SendInput(1, &input, sizeof(INPUT));
}

void DoomInput::SendMouse(int dx, int dy)
{
    INPUT input = {};
    input.type = INPUT_MOUSE;
    input.mi.dx = dx;
    input.mi.dy = dy;
    input.mi.dwFlags = MOUSEEVENTF_MOVE;

    SendInput(1, &input, sizeof(INPUT));
}

void DoomInput::SendCommand(GestureType gesture)
{
    static HWND hwnd = nullptr;

    if (!hwnd)
    {
        hwnd = FindWindowA(nullptr, "Chocolate Doom");

        if (!hwnd)
            hwnd = FindWindowA("ChocolateDoom", nullptr);
    }

    if (!hwnd)
    {
        std::cout << "Chocolate Doom nao encontrado!\n";
        return;
    }

    SetForegroundWindow(hwnd);

    switch (gesture)
    {
        case GestureType::HEAD_UP:
            std::cout << "[HEAD_UP] Frente\n";
            SendKeyPress('W');
            break;

        case GestureType::HEAD_DOWN:
            std::cout << "[HEAD_DOWN] Tras\n";
            SendKeyPress('S');
            break;

        case GestureType::HEAD_LEFT:
            std::cout << "[HEAD_LEFT] Andar esquerda\n";
            SendKeyPress('A');
            break;

        case GestureType::HEAD_RIGHT:
            std::cout << "[HEAD_RIGHT] Andar direita\n";
            SendKeyPress('D');
            break;

        case GestureType::MOVE_HEAD_LEFT:
            std::cout << "[MOVE_HEAD_LEFT] Olhar esquerda\n";
            SendMouse(-25,0);
            break;

        case GestureType::MOVE_HEAD_RIGHT:
            std::cout << "[MOVE_HEAD_RIGHT] Olhar direita\n";
            SendMouse(25,0);
            break;

        case GestureType::SMILE:
            std::cout << "[SMILE] Atirar\n";
            SendKeyPress(VK_CONTROL);
            break;

        case GestureType::POUT:
            std::cout << "[POUT] Trocar arma\n";
            SendKeyPress('1');
            break;

        case GestureType::LEFT_HAND:
            std::cout << "[LEFT_HAND] Correr\n";
            SendKeyPress(VK_SHIFT);
            break;

        case GestureType::RIGHT_HAND:
            std::cout << "[RIGHT_HAND] Correr\n";
            SendKeyPress(VK_SHIFT);
            break;

        case GestureType::BOTH_HANDS:
            std::cout << "[BOTH_HANDS] Pause\n";
            SendKeyPress(VK_ESCAPE);
            break;

        case GestureType::NONE:
        default:
            break;
    }
}