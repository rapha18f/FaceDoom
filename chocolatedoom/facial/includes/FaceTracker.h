#pragma once

#include <opencv2/opencv.hpp>

struct FaceState
{
    bool faceFound = false;

    bool headUp = false;
    bool headDown = false;
    bool headLeft = false;
    bool headRight = false;

    bool blinkLeft = false;
    bool blinkRight = false;

    bool smile = false;

    bool tongue = false;

    bool pout = false;

    bool cheeks = false;
};

class FaceTracker
{
public:

    FaceTracker();
    FaceTracker::FaceTracker(){}
    bool initialize();
    bool FaceTracker::initialize(){
        bool ok = true;

        ok &= faceCascade.load(
            "../facial/data/haarcascade_frontalface_default.xml");

        ok &= eyeCascade.load(
            "../facial/data/haarcascade_eye.xml");

        ok &= smileCascade.load(
            "../facial/data/haarcascade_smile.xml");

        return ok;
    }

    FaceState process(const cv::Mat& frame);
    FaceState FaceTracker::process(const cv::Mat& frame){
        FaceState state;

        cv::Mat gray;
        
        cv::cvtColor(frame, gray, cv::COLOR_BGR2GRAY);

        std::vector<cv::Rect> faces;

        faceCascade.detectMultiScale(
            gray,
            faces,
            1.1,
            4
        );

        if(faces.empty())
            return state;

        state.faceFound = true;

        cv::rectangle(
            frame,
            faces[0],
            cv::Scalar(0,255,0),
            2
        );
        cv::Mat roi = gray(faces[0]);

        std::vector<cv::Rect> smiles;

        smileCascade.detectMultiScale(
            roi,
            smiles,
            1.7,
            20
        );

        state.smile = !smiles.empty();
        return state;
    }
private:

    cv::CascadeClassifier faceCascade;
    cv::CascadeClassifier eyeCascade;
    cv::CascadeClassifier smileCascade;
};