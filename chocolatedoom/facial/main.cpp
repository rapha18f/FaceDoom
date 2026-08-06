#include "includes/Camera.h"
#include "includes/DoomInput.h"
#include <opencv2/opencv.hpp>
#include <iostream>
#include <thread>
#include <chrono>

// Placeholders: substitua pelas suas funções de detecção (MediaPipe / dlib / etc.)
static std::vector<cv::Point2f> DetectFaceLandmarks(const cv::Mat& frame){
    // TODO: retornar 68 pontos se detectar rosto
    return {};
}
static std::vector<cv::Point2f> DetectLeftHandLandmarks(const cv::Mat& frame){
    // TODO: retornar 21 pontos se detectar mão esquerda
    return {};
}
static std::vector<cv::Point2f> DetectRightHandLandmarks(const cv::Mat& frame){
    // TODO: retornar 21 pontos se detectar mão direita
    return {};
}

int main() {
    cv::VideoCapture cap(0);
    if (!cap.isOpened()) {
        std::cerr << "Erro: nao foi possivel abrir a camera\n";
        return 1;
    }

    DoomInput doom;
    cv::Mat frame;
    const int target_fps = 30;
    const auto frame_delay = std::chrono::milliseconds(1000 / target_fps);

    while (true) {
        auto loop_start = std::chrono::steady_clock::now();

        if (!cap.read(frame) || frame.empty()) {
            std::cerr << "Erro: frame vazio\n";
            break;
        }

        auto face_lm = DetectFaceLandmarks(frame);
        auto left_hand_lm = DetectLeftHandLandmarks(frame);
        auto right_hand_lm = DetectRightHandLandmarks(frame);

        GestureType gesture = ProcessInputs(face_lm, left_hand_lm, right_hand_lm);
        doom.SendCommand(gesture);
        cv::imshow("FaceDoom - Camera", frame);
        int k = cv::waitKey(1);
        if (k == 27) break;
        auto elapsed = std::chrono::steady_clock::now() - loop_start;
        if (elapsed < frame_delay) std::this_thread::sleep_for(frame_delay - elapsed);
    }

    cap.release();
    cv::destroyAllWindows();
    return 0;
}