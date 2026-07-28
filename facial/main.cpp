#include "Camera.h"
#include "DoomInput.h"
#include <opencv2/opencv.hpp>
#include <iostream>

int main() {
    std::cout << "FaceDoom Controller v1.0" << std::endl;
    
    Camera camera;
    if (!camera.open(0)) {
        return -1;
    }
    
    DoomInput input;
    cv::namedWindow("FaceDoom", cv::WINDOW_NORMAL);
    
    std::cout << "Pressione ESC para sair" << std::endl;
    std::cout << "Pressione 's' para testar o comando SMILE" << std::endl;
    
    while (true) {
        cv::Mat frame = camera.capture();
        if (frame.empty()) continue;
        
        cv::putText(frame, "FaceDoom Controller", 
                    cv::Point(10, 30), cv::FONT_HERSHEY_SIMPLEX, 
                    0.8, cv::Scalar(0, 255, 0), 2);
        
        cv::imshow("FaceDoom", frame);
        
        int key = cv::waitKey(1);
        if (key == 27) break;  // ESC
        if (key == 's') {
            input.SendCommand(GestureType::SMILE);
        }
    }
    
    return 0;
}