#include "../includes/SessionLogger.h"

#include <algorithm>
#include <iomanip>
#include <numeric>
#include <sstream>

namespace {

std::vector<std::pair<std::string, bool FaceState::*>> makeGestureList()
{
    return {
        {"forward", &FaceState::forward},
        {"backward", &FaceState::backward},
        {"turnLeft", &FaceState::turnLeft},
        {"turnRight", &FaceState::turnRight},
        {"strafeLeft", &FaceState::strafeLeft},
        {"strafeRight", &FaceState::strafeRight},
        {"fire", &FaceState::fire},
        {"run", &FaceState::run},
        {"use", &FaceState::use},
        {"automap", &FaceState::automap},
        {"pause", &FaceState::pause},
        {"weaponNext", &FaceState::weaponNext}
    };
}

} // namespace

SessionLogger::SessionLogger(const std::string& filePath)
    : filePath_(filePath),
      started_(false),
      totalFrames_(0),
      hasPreviousState_(false),
      previousFaceFound_(false),
      previousHeadUp_(false),
      previousHeadDown_(false),
      previousHeadLeft_(false),
      previousHeadRight_(false),
      previousFaceLeftZone_(false),
      previousFaceRightZone_(false),
      previousSmile_(false),
      previousPout_(false),
      previousLeftHandOpen_(false),
      previousRightHandOpen_(false),
      previousBothHandsOpen_(false)
{
    logFile_.open(filePath_, std::ios::out | std::ios::trunc);
    if (!logFile_.is_open()) {
        std::cerr << "[SessionLogger] Nao foi possivel abrir o arquivo de log: " << filePath_ << "\n";
    }
}

SessionLogger::~SessionLogger()
{
    if (started_)
    {
        finish();
    }
}

void SessionLogger::start()
{
    if (started_)
        return;

    started_ = true;
    startTime_ = std::chrono::steady_clock::now();
    lastFrameTime_ = startTime_;

    if (!logFile_.is_open())
    {
        logFile_.open(filePath_, std::ios::out | std::ios::trunc);
    }

    if (logFile_.is_open())
    {
        logFile_ << "=== FaceDoom Session Log ===\n";
        logFile_ << "arquivo=" << filePath_ << "\n";
        logFile_ << "inicio= " << std::chrono::system_clock::to_time_t(std::chrono::system_clock::now()) << "\n";
        logFile_ << "\n";
        logFile_.flush();
    }
}

void SessionLogger::writeLine(const std::string& message)
{
    if (!logFile_.is_open())
        return;

    logFile_ << message << "\n";
    logFile_.flush();
}

void SessionLogger::logEvent(const std::string& eventName)
{
    if (!logFile_.is_open())
        return;

    auto now = std::chrono::system_clock::now();
    std::time_t nowTime = std::chrono::system_clock::to_time_t(now);

    std::ostringstream oss;
    oss << std::put_time(std::localtime(&nowTime), "%Y-%m-%d %H:%M:%S")
        << " - " << eventName;

    writeLine(oss.str());
}

void SessionLogger::trackTransition(bool current, bool& previous, const std::string& eventName)
{
    if (current && !previous)
    {
        logEvent(eventName);
    }

    previous = current;
}

void SessionLogger::recordFrame(const FaceData& data)
{
    if (!started_)
        start();

    auto now = std::chrono::steady_clock::now();
    double elapsedSeconds = std::chrono::duration<double>(now - startTime_).count();

    if (data.faceFound != previousFaceFound_)
    {
        logEvent(data.faceFound ? "Rosto detectado" : "Rosto nao detectado");
    }
    previousFaceFound_ = data.faceFound;

    if (!data.faceFound)
    {
        previousHeadUp_ = false;
        previousHeadDown_ = false;
        previousHeadLeft_ = false;
        previousHeadRight_ = false;
        previousFaceLeftZone_ = false;
        previousFaceRightZone_ = false;
        previousSmile_ = false;
        previousPout_ = false;
        previousLeftHandOpen_ = false;
        previousRightHandOpen_ = false;
        previousBothHandsOpen_ = false;
    }
    else
    {
        trackTransition(data.headUp, previousHeadUp_, "Levantar a cabeca");
        trackTransition(data.headDown, previousHeadDown_, "Baixar a cabeca");
        trackTransition(data.headLeft, previousHeadLeft_, "Virar a cabeca para a esquerda");
        trackTransition(data.headRight, previousHeadRight_, "Virar a cabeca para a direita");
        trackTransition(data.faceLeftZone, previousFaceLeftZone_, "Cabeca no lado esquerdo da tela");
        trackTransition(data.faceRightZone, previousFaceRightZone_, "Cabeca no lado direito da tela");
        trackTransition(data.smile, previousSmile_, "Sorrir");
        trackTransition(data.pout, previousPout_, "Fazer bico");
        trackTransition(data.leftHandOpen, previousLeftHandOpen_, "Mao esquerda aberta");
        trackTransition(data.rightHandOpen, previousRightHandOpen_, "Mao direita aberta");
        trackTransition(data.bothHandsOpen, previousBothHandsOpen_, "Ambas as maos abertas");
    }

    std::ostringstream oss;
    oss << std::fixed << std::setprecision(2)
        << "[" << elapsedSeconds << "s] "
        << "faceFound=" << (data.faceFound ? 1 : 0)
        << " headLeft=" << (data.headLeft ? 1 : 0)
        << " headRight=" << (data.headRight ? 1 : 0)
        << " headUp=" << (data.headUp ? 1 : 0)
        << " headDown=" << (data.headDown ? 1 : 0)
        << " smile=" << (data.smile ? 1 : 0)
        << " smileConfidence=" << data.smileConfidence
        << " pout=" << (data.pout ? 1 : 0)
        << " leftHand=" << (data.leftHandOpen ? 1 : 0)
        << " rightHand=" << (data.rightHandOpen ? 1 : 0)
        << " bothHands=" << (data.bothHandsOpen ? 1 : 0);

    writeLine(oss.str());
    lastFrameTime_ = now;
}

void SessionLogger::recordGesture(const FaceState& state)
{
    if (!started_)
        start();

    ++totalFrames_;

    const auto gestures = makeGestureList();
    for (const auto& gesture : gestures)
    {
        const std::string& name = gesture.first;
        bool currentValue = state.*gesture.second;
        bool previousValue = hasPreviousState_ ? previousState_.*gesture.second : false;

        if (currentValue && !previousValue)
        {
            ++gestureTriggeredCounts_[name];
        }

        if (currentValue)
        {
            ++gestureActiveFrames_[name];
        }
    }

    previousState_ = state;
    hasPreviousState_ = true;
}

void SessionLogger::finish()
{
    if (!started_)
        return;

    auto now = std::chrono::steady_clock::now();
    double elapsedSeconds = std::chrono::duration<double>(now - startTime_).count();

    std::ostringstream summary;
    summary << "\n=== RESUMO DA SESSAO ===\n";
    summary << "tempo_total_segundos=" << std::fixed << std::setprecision(2) << elapsedSeconds << "\n";
    summary << "frames_processados=" << totalFrames_ << "\n";
    summary << "total_disparos=" << std::accumulate(
        gestureTriggeredCounts_.begin(),
        gestureTriggeredCounts_.end(),
        0,
        [](int sum, const std::pair<std::string, int>& entry) {
            return sum + entry.second;
        })
             << "\n";

    const auto gestures = makeGestureList();
    for (const auto& gesture : gestures)
    {
        const std::string& name = gesture.first;
        int triggers = gestureTriggeredCounts_[name];
        int activeFrames = gestureActiveFrames_[name];
        double percentage = totalFrames_ > 0 ? (100.0 * activeFrames / static_cast<double>(totalFrames_)) : 0.0;

        summary << name << ": disparos=" << triggers
                << " activeFrames=" << activeFrames
                << " percentual=" << std::fixed << std::setprecision(2) << percentage << "%\n";
    }

    summary << "=== FIM DA SESSAO ===\n";
    writeLine(summary.str());

    if (logFile_.is_open())
    {
        logFile_.flush();
        logFile_.close();
    }

    started_ = false;
}
