#ifndef DOOMINPUT_H
#define DOOMINPUT_H
#include <opencv2/core.hpp>
#include <opencv2/imgproc.hpp>
#include <opencv2/objdetect.hpp>
#include <opencv2/xobjdetect.hpp>
#include "FaceState.h"

class DoomInput
{
public:

    DoomInput();
    ~DoomInput();

    void Update(const FaceState& state);

    void SendKeyPress(int vkCode);
    void SendKey(int vkCode, bool pressed);

private:

    void SetKeyState(int vkCode, bool pressed);

    void ReleaseAllKeys();

    void FindDoomWindow();

    void FocusDoom();

    void SendWeaponNext();

    void SendPause();

    void SendAutomap();

    void SendUse();

    void SendFire(bool fire);

    void SendStrafe(bool left, bool right);

    void SendMovement(bool forward, bool backward);

    void SendTurning(bool left, bool right);

    void SendRun(bool run);

    void* hwnd;
};

#endif