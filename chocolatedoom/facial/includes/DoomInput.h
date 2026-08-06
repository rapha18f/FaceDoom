// facial/includes/DoomInput.h

#ifndef DOOMINPUT_H
#define DOOMINPUT_H

enum class GestureType {
    NONE,
    SMILE,
    MOVE_HEAD_LEFT,
    MOVE_HEAD_RIGHT,
    HEAD_LEFT,
    HEAD_RIGHT,
    HEAD_UP,
    HEAD_DOWN,
    LEFT_HAND,
    RIGHT_HAND,
    POUT,
    BOTH_HANDS,
};

#include <windows.h>

class DoomInput {
public:
    void SendKeyPress(WORD vkCode);
    void SendKey(WORD key, bool pressed);
    void SendMouse(int dx, int dy);
    void SendCommand(GestureType gesture);
};

#endif