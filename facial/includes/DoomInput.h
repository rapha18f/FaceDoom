// facial/includes/DoomInput.h

#ifndef DOOMINPUT_H
#define DOOMINPUT_H

enum class GestureType {
    NONE,
    SMILE,
    BLINK,
    HEAD_LEFT,
    HEAD_RIGHT,
    HEAD_UP,
    HEAD_DOWN,
    EYEBROW_UP,
    EYEBROW_DOWN
};

class DoomInput {
public:
    void SendKeyPress(int vkCode);
    void SendKey(int key, bool pressed);
    void SendMouse(int dx, int dy);
    void SendCommand(GestureType gesture);
};

#endif