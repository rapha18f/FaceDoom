#include <opencv2/core.hpp>
#include <opencv2/objdetect.hpp>
#include <opencv2/imgproc.hpp>
#include <vector>
#include <algorithm>
#include <cmath>

#include "../includes/FaceTracker.h"
#include <iostream>


FaceTracker::FaceTracker()
    : smoothX(0.0f),
      smoothY(0.0f),
      headLeftState(false),
      headRightState(false),
      headUpState(false),
      headDownState(false),
      lastFaceCenter(0.0f)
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

    // =========================================================
    // REGIÃO DO ROSTO
    // =========================================================

    cv::Mat faceROI = gray(face);

    // =========================================================
    // SORRISO
    // =========================================================

    std::vector<cv::Rect> smiles;

    smileCascade.detectMultiScale(
        faceROI,
        smiles,
        2.1,
        25,
        0,
        cv::Size(24, 24)
    );

    data.smile = !smiles.empty();

    
    // =========================================================
    // BIQUINHO
    // =========================================================

    /*
        O Haar Cascade de sorriso não detecta biquinho.

        Aqui fazemos uma análise simples da região da boca.

        A boca fica aproximadamente na metade inferior do rosto.
    */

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

        /*
            Threshold adaptativo para destacar regiões
            escuras dentro da boca.
        */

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

        /*
            Critério inicial para biquinho.

            O valor precisa ser ajustado com testes reais.
        */

        if (largestArea > 100.0 &&
            largestContour.width > 10 &&
            largestContour.height > 5)
        {
            float ratio =
                static_cast<float>(largestContour.width) /
                static_cast<float>(largestContour.height);

            /*
                Um biquinho tende a apresentar uma região
                relativamente compacta.

                Este é apenas um primeiro filtro.
            */

            if (ratio < 5.0f)
            {
                data.pout = true;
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

    // =========================================================
    // DEBUG TEXTUAL
    // =========================================================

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

    if (data.pout)
        text += "POUT ";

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