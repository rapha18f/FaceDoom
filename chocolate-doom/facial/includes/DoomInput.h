#ifndef DOOMINPUT_H
#define DOOMINPUT_H

#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif

#include <windows.h>
#include "FaceState.h"

class DoomInput {
public:
    DoomInput();
    ~DoomInput();

    void FindDoomWindow();
    void FocusDoom();
    void SetKeyState(int vkCode, bool down);
    void SendKeyPress(int vkCode);
    void SendMovement(bool forward, bool backward);
    void SendTurning(bool left, bool right);
    void SendStrafe(bool left, bool right);
    void SendRun(bool run);
    void SendFire(bool fire);
    void SendUse();
    void SendAutomap();
    void SendPause();
    void SendWeaponNext();
    void Update(const FaceState& state);
    void ReleaseAllKeys();

private:
    HWND hwnd;
};

#endif