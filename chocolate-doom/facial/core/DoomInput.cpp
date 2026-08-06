// ...existing code...
#include "../includes/DoomInput.h"
#include <windows.h>
#include <iostream>
#include <chrono>
#include <vector>
#include <cmath>
#include <opencv2/core.hpp>

// mapeamento de teclas
#define KEY_W 0x57
#define KEY_A 0x41
#define KEY_S 0x53
#define KEY_D 0x44
#define KEY_E 0x45
#define KEY_TAB VK_TAB
#define KEY_LSHIFT VK_SHIFT
#define KEY_LCTRL 0xA2

static BOOL CALLBACK EnumWindowsFindDoom(HWND hwnd, LPARAM lParam)
{
    char title[256] = {};
    GetWindowTextA(hwnd, title, sizeof(title));
    std::string s = title;
    std::transform(s.begin(), s.end(), s.begin(), ::tolower);

    if (s.find("chocolate doom") != std::string::npos ||
        s.find("doom registered") != std::string::npos)
    {
        HWND* found = reinterpret_cast<HWND*>(lParam);
        *found = hwnd;
        return FALSE; // parar enumeração
    }
    return TRUE;
}

static HWND FindDoomWindow()
{
    HWND hwnd = nullptr;
    EnumWindows(EnumWindowsFindDoom, reinterpret_cast<LPARAM>(&hwnd));
    return hwnd;
}

static void ForceForegroundWindow(HWND hwnd)
{
    if (!hwnd) return;
    DWORD targetThread = GetWindowThreadProcessId(hwnd, nullptr);
    DWORD thisThread = GetCurrentThreadId();

    AttachThreadInput(thisThread, targetThread, TRUE);
    SetForegroundWindow(hwnd);
    SetFocus(hwnd);
    AttachThreadInput(thisThread, targetThread, FALSE);
}

static float dist(const cv::Point2f &a, const cv::Point2f &b){ return cv::norm(a-b); }

bool IsHandPresent(const std::vector<cv::Point2f>& hand_lm) {
    return hand_lm.size() >= 21;
}

bool IsSmiling(const std::vector<cv::Point2f>& lm){
    if(lm.size()<68) return false;
    float mouthW = dist(lm[54], lm[48]);
    float mouthH = dist(lm[66], lm[62]);
    if(mouthH <= 0) return false;
    float ratio = mouthW / mouthH;
    return ratio > 2.0f;
}

bool IsPouting(const std::vector<cv::Point2f>& lm){
    if(lm.size()<68) return false;
    float mouthW = dist(lm[54], lm[48]);
    float mouthH = dist(lm[66], lm[62]);
    if(mouthW <= 0) return false;
    float ratio = mouthH / mouthW;
    return ratio > 0.45f && mouthW < 40.0f;
}

bool IsHeadTurnLeft(const std::vector<cv::Point2f>& lm) {
    if (lm.size() < 68) return false;
    float face_width = dist(lm[0], lm[16]);
    if (face_width <= 0) return false;
    float faceCenterX = (lm[0].x + lm[16].x) * 0.5f;
    float noseX = lm[30].x;
    return ((faceCenterX - noseX) / face_width) > 0.05f;
}

bool IsHeadTurnRight(const std::vector<cv::Point2f>& lm) {
    if (lm.size() < 68) return false;
    float face_width = dist(lm[0], lm[16]);
    if (face_width <= 0) return false;
    float faceCenterX = (lm[0].x + lm[16].x) * 0.5f;
    float noseX = lm[30].x;
    return ((noseX - faceCenterX) / face_width) > 0.05f;
}

bool IsHeadUp(const std::vector<cv::Point2f>& lm){
    if(lm.size()<68) return false;
    float eyeY = (lm[36].y + lm[45].y) * 0.5f;
    float noseY = lm[30].y;
    return (eyeY - noseY) > 0.03f * dist(lm[0], lm[16]); // proporcional
}

bool IsHeadDown(const std::vector<cv::Point2f>& lm){
    if(lm.size()<68) return false;
    float eyeY = (lm[36].y + lm[45].y) * 0.5f;
    float noseY = lm[30].y;
    return (noseY - eyeY) > 0.03f * dist(lm[0], lm[16]);
}

GestureType ProcessInputs(const std::vector<cv::Point2f>& face,
                           const std::vector<cv::Point2f>& left_hand,
                           const std::vector<cv::Point2f>& right_hand)
{
    bool face_ok = (face.size() >= 68);
    bool left_ok = IsHandPresent(left_hand);
    bool right_ok = IsHandPresent(right_hand);

    if (left_ok && right_ok) return GestureType::BOTH_HANDS;
    if (left_ok) return GestureType::LEFT_HAND;
    if (right_ok) return GestureType::RIGHT_HAND;

    if (face_ok) {
        if (IsSmiling(face)) return GestureType::SMILE;
        if (IsPouting(face)) return GestureType::POUT;
        if (IsHeadTurnLeft(face)) return GestureType::HEAD_LEFT;
        if (IsHeadTurnRight(face)) return GestureType::HEAD_RIGHT;
        if (IsHeadUp(face)) return GestureType::HEAD_UP;
        if (IsHeadDown(face)) return GestureType::HEAD_DOWN;
    }

    return GestureType::NONE;
}

void DoomInput::SendKeyPress(WORD vkCode)
{
    INPUT input = {};
    input.type = INPUT_KEYBOARD;
    input.ki.wVk = vkCode;
    input.ki.dwFlags = 0;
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

void DoomInput::SendCommand(GestureType gesture)
{
    static HWND hwnd = nullptr;
    static int currentWeapon = 1;
    static bool runHeld = false;
    static auto lastWeaponTime = std::chrono::steady_clock::now() - std::chrono::milliseconds(1000);

    // teclas que podem ficar "seguradas"
    static bool wDown=false, aDown=false, sDown=false, dDown=false, ctrlDown=false, eDown=false;

    if (!hwnd) {
        hwnd = FindDoomWindow();
    }
    if (!hwnd) {
        std::cout << "Chocolate Doom nao encontrado!\n";
        return;
    }
    ForceForegroundWindow(hwnd);

    if (!runHeld){
        SendKey(KEY_LSHIFT, true);
        runHeld = true;
    }

    if (gesture == GestureType::HEAD_LEFT) {
        if (!aDown) { SendKey(KEY_A, true); aDown = true; }
    } else {
        if (aDown) { SendKey(KEY_A, false); aDown = false; }
    }

    // D (strafe right)
    if (gesture == GestureType::HEAD_RIGHT) {
        if (!dDown) { SendKey(KEY_D, true); dDown = true; }
    } else {
        if (dDown) { SendKey(KEY_D, false); dDown = false; }
    }

    // W (forward)
    if (gesture == GestureType::HEAD_UP) {
        if (!wDown) { SendKey(KEY_W, true); wDown = true; }
    } else {
        if (wDown) { SendKey(KEY_W, false); wDown = false; }
    }

    // S (back)
    if (gesture == GestureType::HEAD_DOWN) {
        if (!sDown) { SendKey(KEY_S, true); sDown = true; }
    } else {
        if (sDown) { SendKey(KEY_S, false); sDown = false; }
    }

    // SMILE => atirar (CTRL) (mantém enquanto o gesto existir)
    if (gesture == GestureType::SMILE) {
        if (!ctrlDown) { SendKey(KEY_LCTRL, true); ctrlDown = true; }
    } else {
        if (ctrlDown) { SendKey(KEY_LCTRL, false); ctrlDown = false; }
    }

    // RIGHT_HAND => interagir (E) (pressiona/release contínuo)
    if (gesture == GestureType::RIGHT_HAND) {
        if (!eDown) { SendKey(KEY_E, true); eDown = true; }
    } else {
        if (eDown) { SendKey(KEY_E, false); eDown = false; }
    }

    // POUT => trocar arma ciclicamente entre 1 e 7 (debounce)
    if (gesture == GestureType::POUT) {
        auto now = std::chrono::steady_clock::now();
        if (std::chrono::duration_cast<std::chrono::milliseconds>(now - lastWeaponTime).count() > 400) {
            char k = '0' + (currentWeapon <= 7 ? currentWeapon : 1);
            SendKeyPress(static_cast<WORD>(k));
            currentWeapon++;
            if (currentWeapon > 7) currentWeapon = 1;
            lastWeaponTime = now;
        }
    }

    // LEFT_HAND => abrir mapa (TAB) - envia um pressionamento curto
    if (gesture == GestureType::LEFT_HAND) {
        SendKeyPress(KEY_TAB);
    }

    // BOTH_HANDS pode mapear para ação especial (opcional)
    if (gesture == GestureType::BOTH_HANDS) {
        // exemplo: abrir inventário (TAB também)
        SendKeyPress(KEY_TAB);
    }

    // se NONE, nada além de liberar teclas já tratadas acima
}