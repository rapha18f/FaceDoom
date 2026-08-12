#include "../includes/SessionLogger.h"
#include <iomanip>
#include <cmath>

SessionLogger::SessionLogger(const std::string& filename)
    : filename(filename),
      totalFrames(0),
      totalFire(0),
      totalForward(0),
      totalBackward(0),
      totalTurnLeft(0),
      totalTurnRight(0),
      totalStrafeLeft(0),
      totalStrafeRight(0),
      totalRun(0),
      totalUse(0),
      totalAutomap(0),
      totalWeaponNext(0),
      totalPause(0)
{
}

SessionLogger::~SessionLogger()
{
    if (logFile.is_open())
    {
        EndSession();
    }
}

void SessionLogger::StartSession()
{
    sessionStart = std::chrono::steady_clock::now();
    
    logFile.open(filename, std::ios::app);
    
    if (!logFile.is_open())
    {
        std::cerr << "[SessionLogger] Falha ao abrir arquivo: " << filename << "\n";
        return;
    }

    LogHeader();
}

void SessionLogger::LogHeader()
{
    logFile << "========================================\n";
    logFile << "       FACEDOOM SESSION LOG\n";
    logFile << "========================================\n\n";
    
    auto now = std::chrono::system_clock::now();
    auto time = std::chrono::system_clock::to_time_t(now);
    
    logFile << "Session Started: " << std::ctime(&time);
    logFile << "\n========================================\n";
    logFile << "FRAME LOG:\n";
    logFile << "========================================\n\n";
}

void SessionLogger::LogFrame(int frameNumber, const FaceData& data, const FaceState& state)
{
    if (!logFile.is_open())
        return;

    totalFrames++;

    // Registrar apenas quando há alguma ação detectada
    if (data.faceFound)
    {
        logFile << "Frame " << frameNumber << " | ";
        
        // Movimentos faciais
        if (data.headUp) logFile << "HeadUp ";
        if (data.headDown) logFile << "HeadDown ";
        if (data.headLeft) logFile << "HeadLeft ";
        if (data.headRight) logFile << "HeadRight ";
        if (data.smile) logFile << "Smile ";
        if (data.pout) logFile << "Pout ";
        if (data.leftHandOpen) logFile << "LeftHand ";
        if (data.rightHandOpen) logFile << "RightHand ";
        if (data.faceLeftZone) logFile << "LeftZone ";
        if (data.faceRightZone) logFile << "RightZone ";
        
        logFile << "\n";

        // Contabilizar ações
        if (state.fire) totalFire++;
        if (state.forward) totalForward++;
        if (state.backward) totalBackward++;
        if (state.turnLeft) totalTurnLeft++;
        if (state.turnRight) totalTurnRight++;
        if (state.strafeLeft) totalStrafeLeft++;
        if (state.strafeRight) totalStrafeRight++;
        if (state.run) totalRun++;
        if (state.use) totalUse++;
        if (state.automap) totalAutomap++;
        if (state.weaponNext) totalWeaponNext++;
        if (state.pause) totalPause++;
    }
}

void SessionLogger::EndSession()
{
    if (!logFile.is_open())
        return;

    LogFooter();
    logFile.close();
}

void SessionLogger::LogFooter()
{
    auto now = std::chrono::system_clock::now();
    auto time = std::chrono::system_clock::to_time_t(now);
    
    auto sessionEnd = std::chrono::steady_clock::now();
    auto duration = std::chrono::duration_cast<std::chrono::seconds>(
        sessionEnd - sessionStart
    ).count();

    logFile << "\n\n========================================\n";
    logFile << "SESSION STATISTICS\n";
    logFile << "========================================\n\n";
    
    logFile << "Session Ended: " << std::ctime(&time);
    logFile << "Total Duration: " << duration << " seconds\n";
    logFile << "Total Frames Processed: " << totalFrames << "\n\n";

    logFile << "ACTION STATISTICS:\n";
    logFile << "-----------------------------------------\n";

    // Calcular percentuais
    float firePercent = totalFrames > 0 ? (totalFire * 100.0f / totalFrames) : 0.0f;
    float forwardPercent = totalFrames > 0 ? (totalForward * 100.0f / totalFrames) : 0.0f;
    float backwardPercent = totalFrames > 0 ? (totalBackward * 100.0f / totalFrames) : 0.0f;
    float turnLeftPercent = totalFrames > 0 ? (totalTurnLeft * 100.0f / totalFrames) : 0.0f;
    float turnRightPercent = totalFrames > 0 ? (totalTurnRight * 100.0f / totalFrames) : 0.0f;
    float strafeLPercent = totalFrames > 0 ? (totalStrafeLeft * 100.0f / totalFrames) : 0.0f;
    float strafeRPercent = totalFrames > 0 ? (totalStrafeRight * 100.0f / totalFrames) : 0.0f;
    float runPercent = totalFrames > 0 ? (totalRun * 100.0f / totalFrames) : 0.0f;
    float usePercent = totalFrames > 0 ? (totalUse * 100.0f / totalFrames) : 0.0f;
    float automapPercent = totalFrames > 0 ? (totalAutomap * 100.0f / totalFrames) : 0.0f;
    float weaponPercent = totalFrames > 0 ? (totalWeaponNext * 100.0f / totalFrames) : 0.0f;
    float pausePercent = totalFrames > 0 ? (totalPause * 100.0f / totalFrames) : 0.0f;

    logFile << std::fixed << std::setprecision(2);
    logFile << "Fire (Smile):        " << totalFire << " frames (" << firePercent << "%)\n";
    logFile << "Forward (Head Up):   " << totalForward << " frames (" << forwardPercent << "%)\n";
    logFile << "Backward (Head Down):" << totalBackward << " frames (" << backwardPercent << "%)\n";
    logFile << "Turn Left:           " << totalTurnLeft << " frames (" << turnLeftPercent << "%)\n";
    logFile << "Turn Right:          " << totalTurnRight << " frames (" << turnRightPercent << "%)\n";
    logFile << "Strafe Left:         " << totalStrafeLeft << " frames (" << strafeLPercent << "%)\n";
    logFile << "Strafe Right:        " << totalStrafeRight << " frames (" << strafeRPercent << "%)\n";
    logFile << "Run:                 " << totalRun << " frames (" << runPercent << "%)\n";
    logFile << "Use (Right Hand):    " << totalUse << " frames (" << usePercent << "%)\n";
    logFile << "Automap (Left Hand): " << totalAutomap << " frames (" << automapPercent << "%)\n";
    logFile << "Weapon Next (Pout):  " << totalWeaponNext << " frames (" << weaponPercent << "%)\n";
    logFile << "Pause (Both Hands):  " << totalPause << " frames (" << pausePercent << "%)\n";

    logFile << "\n========================================\n";
    logFile << "END OF SESSION\n";
    logFile << "========================================\n";
}
