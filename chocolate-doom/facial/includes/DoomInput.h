#ifndef DOOMINPUT_H
#define DOOMINPUT_H
<<<<<<< HEAD
#include <opencv2/core.hpp>
#include <opencv2/imgproc.hpp>
#include <opencv2/objdetect.hpp>
#include <opencv2/xobjdetect.hpp>
=======

#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif

#include <windows.h>
>>>>>>> 7a3eebb6586ac01bec61d33c3925387ac5207a8a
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