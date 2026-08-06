#include "../includes/FaceTracker.h"
#include "../includes/FaceState.h"
#include <opencv2/opencv.hpp>

FaceTracker::FaceTracker() {}

bool FaceTracker::initialize()
{
    const std::string base = "H:/Projetos/Github/FaceDoom/chocolate-doom/facial/data/";
    bool ok = true;
    ok &= faceCascade.load(base + "haarcascade_frontalface_default.xml");
    ok &= eyeCascade.load(base + "haarcascade_eye.xml");
    ok &= smileCascade.load(base + "haarcascade_smile.xml");
    return ok;
}

static cv::Point2f RectCenter(const cv::Rect& r)
{
    return cv::Point2f(r.x + r.width * 0.5f, r.y + r.height * 0.5f);
}

FaceData FaceTracker::Process(const cv::Mat& frame)
{
    FaceData state;

    cv::Mat gray;
    cv::cvtColor(frame, gray, cv::COLOR_BGR2GRAY);
    cv::equalizeHist(gray, gray);

    std::vector<cv::Rect> faces;
    faceCascade.detectMultiScale(gray, faces, 1.1, 4, 0, cv::Size(80, 80));

    if (faces.empty())
        return state;

    state.faceFound = true;
    cv::Rect face = faces[0];
    cv::rectangle(frame, face, cv::Scalar(0, 255, 0), 2);

    cv::Mat faceROI = gray(face);

    std::vector<cv::Rect> eyes;
    eyeCascade.detectMultiScale(faceROI, eyes, 1.1, 3, 0, cv::Size(20, 20));

    if (eyes.size() >= 2) {
        std::sort(eyes.begin(), eyes.end(), [](const cv::Rect& a, const cv::Rect& b) {
            return a.x < b.x;
        });

        cv::Point2f leftEye = RectCenter(eyes[0]);
        cv::Point2f rightEye = RectCenter(eyes[1]);
        leftEye.x += face.x; leftEye.y += face.y;
        rightEye.x += face.x; rightEye.y += face.y;

        cv::Point2f eyesCenter = (leftEye + rightEye) * 0.5f;
        cv::Point2f faceCenter = RectCenter(face);

        float dx = eyesCenter.x - faceCenter.x;
        float dy = eyesCenter.y - faceCenter.y;
        float threshX = face.width * 0.08f;
        float threshY = face.height * 0.06f;

        state.headLeft = dx < -threshX;
        state.headRight = dx > threshX;
        state.headUp = dy < -threshY;
        state.headDown = dy > threshY;

        cv::circle(frame, leftEye, 3, cv::Scalar(255, 0, 0), -1);
        cv::circle(frame, rightEye, 3, cv::Scalar(255, 0, 0), -1);
    }

    std::vector<cv::Rect> smiles;
    smileCascade.detectMultiScale(faceROI, smiles, 1.7, 20, 0, cv::Size(25, 25));
    state.smile = !smiles.empty();

    if (!state.smile) {
        cv::Rect mouthArea(
            face.x + int(face.width * 0.2f),
            face.y + int(face.height * 0.55f),
            int(face.width * 0.6f),
            int(face.height * 0.25f)
        );

        if ((mouthArea & cv::Rect(0, 0, frame.cols, frame.rows)) == mouthArea) {
            cv::Mat mouthROI = gray(mouthArea);
            cv::Mat thresh;
            cv::threshold(mouthROI, thresh, 90, 255, cv::THRESH_BINARY_INV);

            std::vector<std::vector<cv::Point>> contours;
            cv::findContours(thresh, contours, cv::RETR_EXTERNAL, cv::CHAIN_APPROX_SIMPLE);

            if (!contours.empty()) {
                auto maxIt = std::max_element(contours.begin(), contours.end(),
                    [](const std::vector<cv::Point>& a, const std::vector<cv::Point>& b) {
                        return cv::contourArea(a) < cv::contourArea(b);
                    });

                cv::Rect mouthRect = cv::boundingRect(*maxIt);
                float ratio = float(mouthRect.height) / float(mouthRect.width + 1);
                state.pout = ratio > 0.45f && mouthRect.width > 15;
            }

            cv::rectangle(frame, mouthArea, cv::Scalar(255, 0, 0), 1);
        }
    }

    return state;
}