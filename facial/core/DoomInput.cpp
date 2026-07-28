// facial/core/DoomInput.cpp

#include <windows.h>
#include <iostream>
#include "../includes/DoomInput.h"

void DoomInput::SendKeyPress(int vkCode) {
    // Pressiona a tecla
    keybd_event(vkCode, 0, 0, 0);
    // Pequeno delay
    Sleep(50);
    // Solta a tecla
    keybd_event(vkCode, 0, KEYEVENTF_KEYUP, 0);
}

void DoomInput::SendKey(int key, bool pressed) {
    INPUT input = {0};
    input.type = INPUT_KEYBOARD;
    input.ki.wVk = key;
    input.ki.dwFlags = pressed ? 0 : KEYEVENTF_KEYUP;
    SendInput(1, &input, sizeof(INPUT));
}

void DoomInput::SendMouse(int dx, int dy) {
    INPUT input = {0};
    input.type = INPUT_MOUSE;
    input.mi.dx = dx;
    input.mi.dy = dy;
    input.mi.dwFlags = MOUSEEVENTF_MOVE;
    SendInput(1, &input, sizeof(INPUT));
}

void DoomInput::SendCommand(GestureType gesture) {
    // CORRIGIDO: Usar FindWindowA com string normal (sem L)
    HWND hwnd = FindWindowA(NULL, "Chocolate Doom");
    if (!hwnd) {
        // Tenta encontrar por classe também
        hwnd = FindWindowA("ChocolateDoom", NULL);
    }
    if (!hwnd) {
        std::cout << "⚠️ Doom nao encontrado!" << std::endl;
        return;
    }
    
    // Traz a janela do Doom para o foco
    SetForegroundWindow(hwnd);
    SetFocus(hwnd);
    Sleep(20);
    
    switch(gesture) {
        case GestureType::SMILE:
            std::cout << "😊 Sorriso - ATIRANDO!" << std::endl;
            SendKeyPress(VK_CONTROL);
            break;
            
        case GestureType::BLINK:
            std::cout << "👀 Piscada - USANDO!" << std::endl;
            SendKeyPress('E');
            break;
            
        case GestureType::HEAD_LEFT:
            std::cout << "👈 Olhar esquerda" << std::endl;
            SendMouse(-30, 0);
            break;
            
        case GestureType::HEAD_RIGHT:
            std::cout << "👉 Olhar direita" << std::endl;
            SendMouse(30, 0);
            break;
            
        case GestureType::HEAD_UP:
            std::cout << "☝️ Olhar cima" << std::endl;
            SendMouse(0, -20);
            break;
            
        case GestureType::HEAD_DOWN:
            std::cout << "👇 Olhar baixo" << std::endl;
            SendMouse(0, 20);
            break;
            
        case GestureType::EYEBROW_UP:
            std::cout << "🤨 Andar frente (W)" << std::endl;
            SendKeyPress('W');
            break;
            
        case GestureType::EYEBROW_DOWN:
            std::cout << "😠 Andar tras (S)" << std::endl;
            SendKeyPress('S');
            break;
            
        default:
            break;
    }
}