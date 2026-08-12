#include <iostream>
#include "../includes/DoomInput.h"
#include "../includes/FaceState.h"

DoomInput::DoomInput()
    : hwnd(nullptr)
{
}

DoomInput::~DoomInput()
{
    ReleaseAllKeys();
}

void DoomInput::FindDoomWindow()
{
    HWND window = FindWindowA(
        nullptr,
        "DOOM Registered - Chocolate Doom 3.1.1"
    );

    if (!window)
    {
        window = FindWindowA(
            nullptr,
            "Doom"
        );
    }

    hwnd = window;
}

void DoomInput::FocusDoom()
{
    HWND window =
        static_cast<HWND>(hwnd);

    if (!window)
        return;

    SetForegroundWindow(window);
    SetFocus(window);
}

void DoomInput::SetKeyState(int vkCode, bool pressed)
{
    INPUT input = {};
    input.type = INPUT_KEYBOARD;
    input.ki.wVk = static_cast<WORD>(vkCode);
    input.ki.wScan = static_cast<WORD>(MapVirtualKeyA(vkCode, MAPVK_VK_TO_VSC));
    input.ki.dwFlags = (pressed ? 0 : KEYEVENTF_KEYUP) | KEYEVENTF_SCANCODE;

    SendInput(1, &input, sizeof(INPUT));
}

void DoomInput::SendKeyPress(
    int vkCode)
{
    SetKeyState(
        vkCode,
        true
    );
    Sleep(30);
    SetKeyState(
        vkCode,
        false
    );
}

void DoomInput::SendMovement(bool forward, bool backward)
{
    static bool upDown = false;
    static bool downDown = false;

    if (forward != upDown) {
        SetKeyState(VK_UP, forward);
        upDown = forward;
    }

    if (backward != downDown) {
        SetKeyState(VK_DOWN, backward);
        downDown = backward;
    }
}

void DoomInput::SendTurning(bool left, bool right)
{
    static bool leftDown = false;
    static bool rightDown = false;

    if (left != leftDown) {
        SetKeyState(VK_LEFT, left);
        leftDown = left;
    }

    if (right != rightDown) {
        SetKeyState(VK_RIGHT, right);
        rightDown = right;
    }
}

void DoomInput::SendStrafe(bool left, bool right)
{
    static bool altDown = false;
    bool strafe = left || right;

    if (strafe != altDown) {
        SetKeyState(VK_LMENU, strafe);
        altDown = strafe;
    }

    static bool leftDown = false;
    static bool rightDown = false;

    if (left != leftDown) {
        SetKeyState(VK_LEFT, left);
        leftDown = left;
    }

    if (right != rightDown) {
        SetKeyState(VK_RIGHT, right);
        rightDown = right;
    }
}

void DoomInput::SendRun(bool run)
{
    static bool shiftDown = false;
    if (run != shiftDown) {
        SetKeyState(VK_LSHIFT, run);
        shiftDown = run;
    }
}

void DoomInput::SendFire(bool fire)
{
    static bool ctrlDown = false;
    if (fire != ctrlDown) {
        SetKeyState(VK_LCONTROL, fire);
        ctrlDown = fire;
    }
}

void DoomInput::SendUse()
{
    SendKeyPress(VK_SPACE);
}

void DoomInput::SendAutomap()
{
    SendKeyPress(VK_TAB);
}

void DoomInput::SendPause()
{
    SendKeyPress(VK_ESCAPE);
}

void DoomInput::SendWeaponNext()
{
    static int weapon = 2; // Inicia alternando a partir da arma 2 (Pistola/Shotgun)

    SendKeyPress('0' + weapon);

    weapon++;
    if (weapon > 7) weapon = 1;
}

void DoomInput::Update(const FaceState& state)
{
    if (!hwnd)
    {
        FindDoomWindow();
        if (!hwnd) return;
    }

    // Movimento / Rotação / Tiro
    SendMovement(state.forward, state.backward);
    SendTurning(state.turnLeft, state.turnRight);
    SendStrafe(state.strafeLeft, state.strafeRight);
    SendRun(state.run);
    SendFire(state.fire);

    // Mão Direita = Spacebar (Use)
    static bool previousUse = false;
    if (state.use && !previousUse) {
        SendUse();
    }
    previousUse = state.use;

    // Mão Esquerda = Tab (Automap)
    static bool previousAutomap = false;
    if (state.automap && !previousAutomap) {
        SendAutomap();
    }
    previousAutomap = state.automap;

    // Ambas as Mãos = Esc (Pause)
    static bool previousPause = false;
    if (state.pause && !previousPause) {
        SendPause();
    }
    previousPause = state.pause;

    // Biquinho = Trocar de Arma
    static bool previousWeapon = false;
    if (state.weaponNext && !previousWeapon) {
        SendWeaponNext();
    }
    previousWeapon = state.weaponNext;
}

void DoomInput::ReleaseAllKeys()
{
    SetKeyState(VK_UP, false);
    SetKeyState(VK_DOWN, false);
    SetKeyState(VK_LEFT, false);
    SetKeyState(VK_RIGHT, false);
    SetKeyState(VK_LMENU, false);
    SetKeyState(VK_LSHIFT, false);
    SetKeyState(VK_LCONTROL, false);
}