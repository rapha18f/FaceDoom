#include "../includes/FaceTracker.h"
#include <opencv2/core.hpp>
#include <opencv2/imgproc.hpp>
#include <opencv2/objdetect.hpp>
#include <opencv2/xobjdetect.hpp>
#include <opencv2/opencv.hpp>
#include <iostream>
#include <algorithm>
#include <cmath>

FaceTracker::FaceTracker()
    : smoothX(0.0f),
      smoothY(0.0f),
      headLeftState(false),
      headRightState(false),
      headUpState(false),
      headDownState(false),
      lastFaceCenter(0.0f, 0.0f)
{
}

bool FaceTracker::initialize()
{
    const std::string base = "../facial/data/";

    bool faceOK =
        faceCascade.load(base + "haarcascade_frontalface_default.xml");

    bool eyeOK =
        eyeCascade.load(base + "haarcascade_eye.xml");

    bool smileOK =
        smileCascade.load(base + "haarcascade_smile.xml");

    if (!faceOK)
        std::cerr << "[FaceTracker] Falha ao carregar face cascade.\n";

    if (!eyeOK)
        std::cerr << "[FaceTracker] Falha ao carregar eye cascade.\n";

    if (!smileOK)
        std::cerr << "[FaceTracker] Falha ao carregar smile cascade.\n";

    return faceOK && eyeOK && smileOK;
}

FaceData FaceTracker::Process(const cv::Mat& frame)
{
    FaceData data;

    if (frame.empty())
        return data;

    cv::Mat gray;

    if (frame.channels() == 3)
        cv::cvtColor(frame, gray, cv::COLOR_BGR2GRAY);
    else
        gray = frame.clone();

    cv::equalizeHist(gray, gray);

    std::vector<cv::Rect> faces;

    faceCascade.detectMultiScale(
        gray,
        faces,
        1.1,
        5,
        0,
        cv::Size(80, 80)
    );

    if (faces.empty())
    {
        // Não zeramos imediatamente o smoothing.
        // Apenas informamos que o rosto não foi encontrado.
        return data;
    }

    // ---------------------------------------------------------
    // Escolher o maior rosto
    // ---------------------------------------------------------

    auto largest = std::max_element(
        faces.begin(),
        faces.end(),
        [](const cv::Rect& a, const cv::Rect& b)
        {
            return a.area() < b.area();
        }
    );

    cv::Rect face = *largest;

    data.faceFound = true;

    // ---------------------------------------------------------
    // Desenhar rosto
    // ---------------------------------------------------------

    cv::rectangle(
        const_cast<cv::Mat&>(frame),
        face,
        cv::Scalar(0, 255, 0),
        2
    );

    // ---------------------------------------------------------
    // Centro do rosto
    // ---------------------------------------------------------

    cv::Point2f faceCenter(
        face.x + face.width * 0.5f,
        face.y + face.height * 0.5f
    );

    cv::Point2f frameCenter(
        frame.cols * 0.5f,
        frame.rows * 0.5f
    );

    // ---------------------------------------------------------
    // Normalização
    // ---------------------------------------------------------

    float dx =
        (faceCenter.x - frameCenter.x)
        / static_cast<float>(frame.cols);

    float dy =
        (faceCenter.y - frameCenter.y)
        / static_cast<float>(frame.rows);

    // ---------------------------------------------------------
    // Smoothing
    // ---------------------------------------------------------

    const float alpha = 0.45f;

    smoothX =
        alpha * dx +
        (1.0f - alpha) * smoothX;

    smoothY =
        alpha * dy +
        (1.0f - alpha) * smoothY;

    // ---------------------------------------------------------
    // Deadzone
    // ---------------------------------------------------------

    const float thresholdX = 0.10f;
    const float thresholdY = 0.10f;

    // ---------------------------------------------------------
    // Esquerda / direita
    // ---------------------------------------------------------

    if (smoothX < -thresholdX)
    {
        headLeftState = true;
        headRightState = false;
    }
    else if (smoothX > thresholdX)
    {
        headRightState = true;
        headLeftState = false;
    }
    else
    {
        headLeftState = false;
        headRightState = false;
    }

    // ---------------------------------------------------------
    // Cima / baixo
    // ---------------------------------------------------------

    if (smoothY < -thresholdY)
    {
        headUpState = true;
        headDownState = false;
    }
    else if (smoothY > thresholdY)
    {
        headDownState = true;
        headUpState = false;
    }
    else
    {
        headUpState = false;
        headDownState = false;
    }

    data.headLeft = headLeftState;
    data.headRight = headRightState;
    data.headUp = headUpState;
    data.headDown = headDownState;

    // ---------------------------------------------------------
    // Zonas de strafe
    // ---------------------------------------------------------

    float normalizedX =
        faceCenter.x / static_cast<float>(frame.cols);

    data.faceLeftZone =
        normalizedX < 0.20f;

    data.faceRightZone =
        normalizedX > 0.80f;

    // ---------------------------------------------------------
    // Sorriso
    // ---------------------------------------------------------

    cv::Mat faceROI = gray(face);

    std::vector<cv::Rect> smiles;

    smileCascade.detectMultiScale(
        faceROI,
        smiles,
        1.7,
        20,
        0,
        cv::Size(30, 30)
    );

    data.smile = !smiles.empty();

    // ---------------------------------------------------------
    // Debug visual
    // ---------------------------------------------------------

    cv::circle(
        const_cast<cv::Mat&>(frame),
        faceCenter,
        5,
        cv::Scalar(0, 0, 255),
        -1
    );

    cv::line(
        const_cast<cv::Mat&>(frame),
        cv::Point(frameCenter.x - 20, frameCenter.y),
        cv::Point(frameCenter.x + 20, frameCenter.y),
        cv::Scalar(255, 0, 0),
        1
    );

    cv::line(
        const_cast<cv::Mat&>(frame),
        cv::Point(frameCenter.x, frameCenter.y - 20),
        cv::Point(frameCenter.x, frameCenter.y + 20),
        cv::Scalar(255, 0, 0),
        1
    );

    // ---------------------------------------------------------
    // Debug textual
    // ---------------------------------------------------------

    std::string text;

    if (data.headUp)
        text += "UP ";

    if (data.headDown)
        text += "DOWN ";

    if (data.headLeft)
        text += "LEFT ";

    if (data.headRight)
        text += "RIGHT ";

    if (data.faceLeftZone)
        text += "STRAFE-L ";

    if (data.faceRightZone)
        text += "STRAFE-R ";

    if (data.smile)
        text += "SMILE ";

    cv::putText(
        const_cast<cv::Mat&>(frame),
        text,
        cv::Point(20, 30),
        cv::FONT_HERSHEY_SIMPLEX,
        0.7,
        cv::Scalar(0, 255, 255),
        2
    );

    return data;
}