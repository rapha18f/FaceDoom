#include "../includes/FaceTracker.h"

#include <opencv2/opencv.hpp>
#include <iostream>
#include <algorithm>
#include <cmath>

FaceTracker::FaceTracker()
    : smoothX(0.0f),
      smoothY(0.0f),
            smilePositiveFrames(0),
            smileNegativeFrames(0),
            smileConfirmed(false),
      headLeftState(false),
      headRightState(false),
      headUpState(false),
      headDownState(false),
<<<<<<< HEAD
      lastFaceCenter(0.0f, 0.0f)
=======
      smileStableFrames(0),
      lastFaceCenter(0.0f)
>>>>>>> 339a954 (Add facial tracking session logger and smile precision fix)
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
        smilePositiveFrames = 0;
        smileNegativeFrames = 0;
        smileConfirmed = false;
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

<<<<<<< HEAD
    cv::Rect smileRegion(
        face.x + static_cast<int>(face.width * 0.15f),
        face.y + static_cast<int>(face.height * 0.50f),
        static_cast<int>(face.width * 0.70f),
        static_cast<int>(face.height * 0.35f)
    );

    smileRegion &= cv::Rect(0, 0, gray.cols, gray.rows);

    if (smileRegion.width > 0 && smileRegion.height > 0)
=======
    cv::Mat faceROI = gray(face);

    int mouthX =
        static_cast<int>(faceROI.cols * 0.20);

    int mouthY =
        static_cast<int>(faceROI.rows * 0.52);

    int mouthW =
        static_cast<int>(faceROI.cols * 0.60);

    int mouthH =
        static_cast<int>(faceROI.rows * 0.30);

    // =========================================================
    // SORRISO EXPLÍCITO (EVITA GATILHO FACIL)
    // =========================================================

    std::vector<cv::Rect> smiles;
    smileCascade.detectMultiScale(
        faceROI,
        smiles,
        1.8,
        35,
        0,
        cv::Size(30, 30)
    );

    bool cascadeSmile = !smiles.empty();
    float mouthScore = 0.0f;

    std::vector<std::vector<cv::Point>> contours;
    cv::Rect mouthRect;

    if (mouthX >= 0 &&
        mouthY >= 0 &&
        mouthX + mouthW <= faceROI.cols &&
        mouthY + mouthH <= faceROI.rows)
    {
        mouthRect = cv::Rect(mouthX, mouthY, mouthW, mouthH);
        cv::Mat mouthROI = faceROI(mouthRect);

        cv::Mat mouthBinary;
        cv::GaussianBlur(
            mouthROI,
            mouthROI,
            cv::Size(5, 5),
            0
        );

        cv::adaptiveThreshold(
            mouthROI,
            mouthBinary,
            255,
            cv::ADAPTIVE_THRESH_GAUSSIAN_C,
            cv::THRESH_BINARY_INV,
            11,
            3
        );

        cv::findContours(
            mouthBinary,
            contours,
            cv::RETR_EXTERNAL,
            cv::CHAIN_APPROX_SIMPLE
        );

        double largestArea = 0.0;
        cv::Rect largestContour;

        for (const auto& contour : contours)
        {
            if (contour.empty()) continue;

            int minX = contour[0].x, maxX = contour[0].x;
            int minY = contour[0].y, maxY = contour[0].y;

            for (const auto& pt : contour)
            {
                if (pt.x < minX) minX = pt.x;
                if (pt.x > maxX) maxX = pt.x;
                if (pt.y < minY) minY = pt.y;
                if (pt.y > maxY) maxY = pt.y;
            }

            int w = maxX - minX;
            int h = maxY - minY;
            double area = static_cast<double>(w * h);

            if (area > largestArea)
            {
                largestArea = area;
                largestContour = cv::Rect(minX, minY, w, h);
            }
        }

        if (largestArea > 0.0)
        {
            float ratio = static_cast<float>(largestContour.width) /
                std::max(1.0f, static_cast<float>(largestContour.height));

            float openness = std::min(1.0f, static_cast<float>(largestArea) / 1200.0f);
            float widthFactor = std::min(1.0f, static_cast<float>(largestContour.width) / 90.0f);
            float heightFactor = std::min(1.0f, 1.0f - (static_cast<float>(largestContour.height) / std::max(1.0f, static_cast<float>(mouthROI.rows))));

            mouthScore = openness * 0.5f + widthFactor * 0.3f + heightFactor * 0.2f;

            if (ratio < 1.2f || ratio > 5.5f)
            {
                mouthScore *= 0.6f;
            }
        }
    }

    const float explicitSmileThreshold = 0.72f;
    const int requiredStableFrames = 2;

    if (cascadeSmile && mouthScore >= explicitSmileThreshold)
    {
        smileStableFrames++;
    }
    else
    {
        smileStableFrames = std::max(0, smileStableFrames - 1);
    }

    data.smileConfidence = std::max(0.0f, std::min(1.0f, mouthScore));
    data.smile = smileStableFrames >= requiredStableFrames;

    // =========================================================
    // BIQUINHO
    // =========================================================

    // Garantir que a região é válida
    if (mouthX >= 0 &&
        mouthY >= 0 &&
        mouthX + mouthW <= faceROI.cols &&
        mouthY + mouthH <= faceROI.rows)
>>>>>>> 339a954 (Add facial tracking session logger and smile precision fix)
    {
        cv::Mat smileROI = gray(smileRegion);

        std::vector<cv::Rect> smiles;

        smileCascade.detectMultiScale(
            smileROI,
            smiles,
            1.2,
            30,
            0,
            cv::Size(30, 15)
        );

        bool smileDetected = !smiles.empty();

        if (smileDetected)
        {
            smilePositiveFrames++;
            smileNegativeFrames = 0;
        }
        else
        {
            smileNegativeFrames++;
            smilePositiveFrames = 0;
        }

        if (smilePositiveFrames >= 3)
            smileConfirmed = true;

        if (smileNegativeFrames >= 2)
            smileConfirmed = false;

        data.smile = smileConfirmed;
    }
    else
    {
        smilePositiveFrames = 0;
        smileNegativeFrames++;

        if (smileNegativeFrames >= 2)
            smileConfirmed = false;

        data.smile = false;
    }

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