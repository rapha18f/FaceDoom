#include "../includes/MovementLogger.h"

#include <chrono>
#include <ctime>
#include <filesystem>
#include <fstream>
#include <iomanip>
#include <iostream>

MovementLogger::MovementLogger(const std::string& outputPath)
    : output(),
      previousFaceFound(false),
      previousHeadUp(false),
      previousHeadDown(false),
      previousHeadLeft(false),
      previousHeadRight(false),
      previousFaceLeftZone(false),
      previousFaceRightZone(false),
      previousSmile(false),
      previousPout(false),
      previousLeftHandOpen(false),
      previousRightHandOpen(false),
      previousBothHandsOpen(false)
{
    std::filesystem::path logPath(outputPath);

    if (logPath.has_parent_path())
    {
        std::error_code ec;
        std::filesystem::create_directories(logPath.parent_path(), ec);
    }

    output.open(
        logPath,
        std::ios::out | std::ios::app
    );

    if (!output.is_open())
    {
        std::cerr
            << "[MovementLogger] Nao foi possivel abrir o arquivo de log.\n";
    }
}

void MovementLogger::LogEvent(const std::string& eventName)
{
    if (!output.is_open())
        return;

    auto now = std::chrono::system_clock::now();
    std::time_t nowTime = std::chrono::system_clock::to_time_t(now);

    output
        << std::put_time(
            std::localtime(&nowTime),
            "%Y-%m-%d %H:%M:%S"
        )
        << " - "
        << eventName
        << '\n';

    output.flush();
}

void MovementLogger::TrackTransition(
    bool current,
    bool& previous,
    const std::string& eventName)
{
    if (current && !previous)
    {
        LogEvent(eventName);
    }

    previous = current;
}

void MovementLogger::Update(const FaceData& data)
{
    if (!output.is_open())
        return;

    if (data.faceFound != previousFaceFound)
    {
        LogEvent(
            data.faceFound
                ? "Rosto detectado"
                : "Rosto nao detectado"
        );
    }

    previousFaceFound = data.faceFound;

    if (!data.faceFound)
    {
        previousHeadUp = false;
        previousHeadDown = false;
        previousHeadLeft = false;
        previousHeadRight = false;
        previousFaceLeftZone = false;
        previousFaceRightZone = false;
        previousSmile = false;
        previousPout = false;
        previousLeftHandOpen = false;
        previousRightHandOpen = false;
        previousBothHandsOpen = false;

        return;
    }

    TrackTransition(
        data.headUp,
        previousHeadUp,
        "Levantar a cabeca"
    );

    TrackTransition(
        data.headDown,
        previousHeadDown,
        "Baixar a cabeca"
    );

    TrackTransition(
        data.headLeft,
        previousHeadLeft,
        "Virar a cabeca para a esquerda"
    );

    TrackTransition(
        data.headRight,
        previousHeadRight,
        "Virar a cabeca para a direita"
    );

    TrackTransition(
        data.faceLeftZone,
        previousFaceLeftZone,
        "Cabeca no lado esquerdo da tela"
    );

    TrackTransition(
        data.faceRightZone,
        previousFaceRightZone,
        "Cabeca no lado direito da tela"
    );

    TrackTransition(
        data.smile,
        previousSmile,
        "Sorrir"
    );

    TrackTransition(
        data.pout,
        previousPout,
        "Fazer bico"
    );

    TrackTransition(
        data.leftHandOpen,
        previousLeftHandOpen,
        "Mao esquerda aberta"
    );

    TrackTransition(
        data.rightHandOpen,
        previousRightHandOpen,
        "Mao direita aberta"
    );

    TrackTransition(
        data.bothHandsOpen,
        previousBothHandsOpen,
        "Ambas as maos abertas"
    );
}