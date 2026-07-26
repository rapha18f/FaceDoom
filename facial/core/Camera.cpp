#include <opencv2/opencv.hpp>
#include <opencv2/face.hpp>
#include <vector>
#include <mutex>

static cv::VideoCapture cap;
static cv::Mat currentFrame;
static std::mutex frameMutex;
static bool cameraInitialized = false;

extern "C" {

void Face_InitCamera() {
    if (cameraInitialized) return;
    
    cap.open(0);
    if (!cap.isOpened()) {
        printf("FaceDoom: ERRO - Não foi possível abrir a webcam!\n");
        return;
    }
    
    cap.set(cv::CAP_PROP_FRAME_WIDTH, 320);
    cap.set(cv::CAP_PROP_FRAME_HEIGHT, 240);
    cameraInitialized = true;
    printf("FaceDoom: Webcam inicializada com sucesso!\n");
}

void Face_CaptureFrame() {
    if (!cameraInitialized) return;
    
    cv::Mat frame;
    cap >> frame;
    if (frame.empty()) return;
    
    std::lock_guard<std::mutex> lock(frameMutex);
    frame.copyTo(currentFrame);
}

unsigned char* Face_GetFrameData(int* width, int* height) {
    if (!cameraInitialized || currentFrame.empty()) {
        *width = 0;
        *height = 0;
        return NULL;
    }
    
    std::lock_guard<std::mutex> lock(frameMutex);
    cv::Mat rgb;
    cv::cvtColor(currentFrame, rgb, cv::COLOR_BGR2RGB);
    
    *width = rgb.cols;
    *height = rgb.rows;
    unsigned char* data = (unsigned char*)malloc(rgb.total() * 3);
    memcpy(data, rgb.data, rgb.total() * 3);
    return data;
}

}