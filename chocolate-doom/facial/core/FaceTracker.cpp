#include <opencv2/core.hpp>
#include <opencv2/imgproc.hpp>
#include <opencv2/imgproc/imgproc.hpp>
#include <opencv2/objdetect.hpp>
#include <opencv2/xobjdetect.hpp>
#include <vector>
#include <algorithm>
#include <cmath>
#include <iostream>

#include "../includes/FaceTracker.h"

FaceTracker::FaceTracker()
    : smoothX(0.0f),
      smoothY(0.0f),
            smilePositiveFrames(0),
            smileNegativeFrames(0),
            smileConfirmed(false),
            smileConfidenceScore(0.0f),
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

    // =========================================================
    // NENHUM ROSTO
    // =========================================================

    if (faces.empty())
    {
        smilePositiveFrames = 0;
        smileNegativeFrames = 0;
        smileConfirmed = false;
        return data;
    }

    // =========================================================
    // ESCOLHER O MAIOR ROSTO
    // =========================================================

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

    // =========================================================
    // DESENHAR ROSTO
    // =========================================================

    cv::rectangle(
        const_cast<cv::Mat&>(frame),
        face,
        cv::Scalar(0, 255, 0),
        2
    );

    // =========================================================
    // CENTRO DO ROSTO
    // =========================================================

    cv::Point2f faceCenter(
        face.x + face.width * 0.5f,
        face.y + face.height * 0.5f
    );

    cv::Point2f frameCenter(
        frame.cols * 0.5f,
        frame.rows * 0.5f
    );

    // =========================================================
    // POSIÇÃO NORMALIZADA
    // =========================================================

    float dx =
        (faceCenter.x - frameCenter.x)
        / static_cast<float>(frame.cols);

    float dy =
        (faceCenter.y - frameCenter.y)
        / static_cast<float>(frame.rows);

    // =========================================================
    // SMOOTHING
    // =========================================================

    const float alpha = 0.45f;

    smoothX =
        alpha * dx +
        (1.0f - alpha) * smoothX;

    smoothY =
        alpha * dy +
        (1.0f - alpha) * smoothY;

    // =========================================================
    // DEADZONE
    // =========================================================

    const float thresholdX = 0.10f;
    const float thresholdY = 0.10f;

    // =========================================================
    // CABEÇA ESQUERDA / DIREITA
    // =========================================================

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

    // =========================================================
    // CABEÇA CIMA / BAIXO
    // =========================================================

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

    // =========================================================
    // ZONAS DE STRAFE
    // =========================================================

    float normalizedX =
        faceCenter.x / static_cast<float>(frame.cols);

    data.faceLeftZone =
        normalizedX < 0.20f;

    data.faceRightZone =
        normalizedX > 0.80f;

    // ---------------------------------------------------------
    // Sorriso - MELHORADO: Menos Sensível
    // ---------------------------------------------------------
    // Requisitos para considerar um sorriso como explícito:
    // 1. Mínimo 2 detecções de sorriso na ROI
    // 2. Pontuação de confiança baseada em tamanho e quantidade
    // 3. Exigir 6 frames consecutivos (ao invés de 3)
    // 4. Remover apenas com 3 frames negativos

    cv::Rect smileRegion(
        face.x + static_cast<int>(face.width * 0.15f),
        face.y + static_cast<int>(face.height * 0.50f),
        static_cast<int>(face.width * 0.70f),
        static_cast<int>(face.height * 0.35f)
    );

    smileRegion &= cv::Rect(0, 0, gray.cols, gray.rows);

    if (smileRegion.width > 0 && smileRegion.height > 0)
    {
        cv::Mat smileROI = gray(smileRegion);

        std::vector<cv::Rect> smiles;

        // detectMultiScale com parâmetros mais rigorosos
        smileCascade.detectMultiScale(
            smileROI,
            smiles,
            1.15,  // Aumentado de 1.2 para ser mais rigoroso
            35,    // Aumentado de 30 para exigir mais redundância
            0,
            cv::Size(35, 20)  // Aumentado de (30, 15) - requer sorrisos maiores
        );

        // Calcular pontuação de confiança baseada em:
        // 1. Quantidade de detecções
        // 2. Tamanho das detecções
        float confidenceScore = 0.0f;
        
        if (smiles.size() >= 2)  // Mínimo 2 detecções
        {
            // Cada detecção adiciona à confiança
            confidenceScore = std::min(1.0f, static_cast<float>(smiles.size()) * 0.25f);
            
            // Aumentar confiança se sorrisos são maiores
            for (const auto& smile : smiles)
            {
                float sizeScore = std::min(1.0f, 
                    static_cast<float>(smile.area()) / (smileRegion.width * smileRegion.height)
                );
                confidenceScore = std::min(1.0f, confidenceScore + sizeScore * 0.15f);
            }
        }
        else if (smiles.size() == 1)
        {
            // Uma detecção isolada tem baixa confiança
            confidenceScore = 0.3f;
        }

        smileConfidenceScore = confidenceScore;

        bool smileDetected = (confidenceScore >= 0.5f);  // Threshold de 50% de confiança

        if (smileDetected)
        {
            smilePositiveFrames++;
            smileNegativeFrames = 0;
        }
        else
        {
            smileNegativeFrames++;
            if (smilePositiveFrames > 0) smilePositiveFrames--;
        }

        // Exigir 6 frames consecutivos para confirmação (ao invés de 3)
        if (smilePositiveFrames >= 6)
            smileConfirmed = true;

        // 3 frames negativos para remover confirmação
        if (smileNegativeFrames >= 3)
            smileConfirmed = false;

        data.smile = smileConfirmed;
    }
    else
    {
        smilePositiveFrames = 0;
        smileNegativeFrames++;
        smileConfidenceScore = 0.0f;

        if (smileNegativeFrames >= 3)
            smileConfirmed = false;

        data.smile = false;
    }
    
    // =========================================================
    // BIQUINHO
    // =========================================================

    int mouthX =
        static_cast<int>(faceROI.cols * 0.20);

    int mouthY =
        static_cast<int>(faceROI.rows * 0.52);

    int mouthW =
        static_cast<int>(faceROI.cols * 0.60);

    int mouthH =
        static_cast<int>(faceROI.rows * 0.30);

    // Garantir que a região é válida
    if (mouthX >= 0 &&
        mouthY >= 0 &&
        mouthX + mouthW <= faceROI.cols &&
        mouthY + mouthH <= faceROI.rows)
    {
        cv::Rect mouthRect(
            mouthX,
            mouthY,
            mouthW,
            mouthH
        );

        cv::Mat mouthROI =
            faceROI(mouthRect);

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

        /*
            Procuramos contornos.
        */

        std::vector<std::vector<cv::Point>> contours;

        cv::findContours(
            mouthBinary,
            contours,
            cv::RETR_EXTERNAL,
            cv::CHAIN_APPROX_SIMPLE
        );

        double largestArea = 0.0;
        cv::Rect largestContour;

        for (const auto& contour : contours) {
            if (contour.empty()) continue;

            int minX = contour[0].x, maxX = contour[0].x;
            int minY = contour[0].y, maxY = contour[0].y;

            for (const auto& pt : contour) {
                if (pt.x < minX) minX = pt.x;
                if (pt.x > maxX) maxX = pt.x;
                if (pt.y < minY) minY = pt.y;
                if (pt.y > maxY) maxY = pt.y;
            }

            int w = maxX - minX;
            int h = maxY - minY;
            double area = static_cast<double>(w * h);

            if (area > largestArea) {
                largestArea = area;
                largestContour = cv::Rect(minX, minY, w, h);
            }
        }

        if (data.smile) {
            data.pout = false;
        } else {
            if (!data.smile && largestArea > 150.0 && largestContour.width > 10 && largestContour.height > 8) {
                float ratio = static_cast<float>(largestContour.width) / static_cast<float>(largestContour.height);
                if (ratio < 2.2f) {
                    data.pout = true;
                }
            }
        }

        // Mostrar região analisada
        cv::rectangle(
            const_cast<cv::Mat&>(frame),
            cv::Rect(
                face.x + mouthX,
                face.y + mouthY,
                mouthW,
                mouthH
            ),
            cv::Scalar(255, 0, 255),
            2
        );
    }

    // =========================================================
    // DETECÇÃO DE MÃOS (Regiões laterais por detecção de pele)
    // =========================================================
    cv::Mat hsv;
    cv::cvtColor(frame, hsv, cv::COLOR_BGR2HSV);

    cv::Mat skinMask1, skinMask2, skinMask;
    cv::inRange(hsv, cv::Scalar(0, 10, 30), cv::Scalar(25, 255, 255), skinMask1);
    cv::inRange(hsv, cv::Scalar(165, 10, 30), cv::Scalar(180, 255, 255), skinMask2);
    cv::bitwise_or(skinMask1, skinMask2, skinMask);

    int handW = static_cast<int>(frame.cols * 0.25);
    int handH = static_cast<int>(frame.rows * 0.60);
    int handY = static_cast<int>(frame.rows * 0.20);

    cv::Rect leftHandROI(0, handY, handW, handH);
    cv::Rect rightHandROI(frame.cols - handW, handY, handW, handH);

    int leftSkinPixels = cv::countNonZero(skinMask(leftHandROI));
    int rightSkinPixels = cv::countNonZero(skinMask(rightHandROI));

    // Limiar acessível para contar a mão levantada
    const int skinThreshold = 1800;

    data.leftHandOpen = (leftSkinPixels > skinThreshold);
    data.rightHandOpen = (rightSkinPixels > skinThreshold);
    data.bothHandsOpen = (data.leftHandOpen && data.rightHandOpen);

    // --- DEBUG TEXTUAL NA TELA ---
    std::string text;
    if (data.headUp) text += "UP ";
    if (data.headDown) text += "DOWN ";
    if (data.headLeft) text += "LEFT ";
    if (data.headRight) text += "RIGHT ";
    if (data.smile) text += "SMILE ";
    if (data.pout) text += "POUT ";
    if (data.leftHandOpen) text += "L-HAND ";
    if (data.rightHandOpen) text += "R-HAND ";
    if (data.bothHandsOpen) text += "BOTH-HANDS ";

    cv::putText(
        const_cast<cv::Mat&>(frame),
        text,
        cv::Point(20, 30),
        cv::FONT_HERSHEY_SIMPLEX,
        0.6,
        cv::Scalar(0, 255, 255),
        2
    );

    // --- DEBUG VISUAL DAS MÃOS ---
    // Desenha as caixas das mãos na tela: FICARÃO VERDES QUANDO A MÃO FOR DETECTADA
    cv::rectangle(
        const_cast<cv::Mat&>(frame),
        leftHandROI,
        data.leftHandOpen ? cv::Scalar(0, 255, 0) : cv::Scalar(0, 0, 255),
        2
    );

    cv::rectangle(
        const_cast<cv::Mat&>(frame),
        rightHandROI,
        data.rightHandOpen ? cv::Scalar(0, 255, 0) : cv::Scalar(0, 0, 255),
        2
    );

    // =========================================================
    // DEBUG VISUAL
    // =========================================================

    cv::circle(
        const_cast<cv::Mat&>(frame),
        faceCenter,
        5,
        cv::Scalar(0, 0, 255),
        -1
    );

    cv::line(
        const_cast<cv::Mat&>(frame),
        cv::Point(
            frameCenter.x - 20,
            frameCenter.y
        ),
        cv::Point(
            frameCenter.x + 20,
            frameCenter.y
        ),
        cv::Scalar(255, 0, 0),
        1
    );

    cv::line(
        const_cast<cv::Mat&>(frame),
        cv::Point(
            frameCenter.x,
            frameCenter.y - 20
        ),
        cv::Point(
            frameCenter.x,
            frameCenter.y + 20
        ),
        cv::Scalar(255, 0, 0),
        1
    );

    return data;
}