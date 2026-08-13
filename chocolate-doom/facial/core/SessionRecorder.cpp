#include "../includes/SessionRecorder.h"

#include <iostream>
#include <iomanip>
#include <sstream>
#include <ctime>
#include <filesystem>

SessionRecorder::SessionRecorder()
    : frameCount(0),
      isRecording(false)
{
}

SessionRecorder::~SessionRecorder()
{
    EndSession();
}

bool SessionRecorder::StartSession(const std::string& filename)
{
    if (isRecording)
    {
        std::cerr
            << "[SessionRecorder] Uma sessão já está em andamento.\n";
        return false;
    }

    std::string filepath =
        filename.empty()
            ? GenerateFilename()
            : filename;

    // Criar diretório "recordings" se não existir
    std::filesystem::path recordPath("recordings");
    std::filesystem::create_directories(recordPath);

    filepath = "recordings/" + std::filesystem::path(filepath).filename().string();

    outputFile.open(
        filepath,
        std::ios::app
    );

    if (!outputFile.is_open())
    {
        std::cerr
            << "[SessionRecorder] Falha ao abrir arquivo: "
            << filepath
            << "\n";
        return false;
    }

    // Forçar flush automático a cada escrita
    outputFile.setf(std::ios::unitbuf);

    sessionStartTime =
        std::chrono::high_resolution_clock::now();

    frameCount = 0;
    isRecording = true;

    WriteHeader();

    std::cout
        << "[SessionRecorder] Sessão iniciada: "
        << filepath
        << "\n";

    return true;
}

void SessionRecorder::EndSession()
{
    if (!isRecording)
        return;

    WriteSummary();

    outputFile.close();
    isRecording = false;

    std::cout
        << "[SessionRecorder] Sessão encerrada. "
        << "Total de frames: "
        << frameCount
        << "\n";
}

void SessionRecorder::RecordFrameData(const FaceData& data)
{
    if (!isRecording || !outputFile.is_open())
        return;

    frameCount++;

    outputFile
        << FormatTimestamp()
        << " | FACE_DATA";

    if (!data.faceFound)
    {
        outputFile
            << " | [ROSTO NÃO DETECTADO]\n";
        return;
    }

    outputFile
        << " |";

    // Detecções de movimento de cabeça
    if (data.headUp)
        outputFile << " Cabeça-para-CIMA |";

    if (data.headDown)
        outputFile << " Cabeça-para-BAIXO |";

    if (data.headLeft)
        outputFile << " Cabeça-para-ESQUERDA |";

    if (data.headRight)
        outputFile << " Cabeça-para-DIREITA |";

    // Posição do rosto na tela
    if (data.faceLeftZone)
        outputFile << " Rosto-CANTO-ESQUERDO |";

    if (data.faceRightZone)
        outputFile << " Rosto-CANTO-DIREITO |";

    // Expressões faciais
    if (data.smile)
        outputFile << " SORRISO |";

    if (data.pout)
        outputFile << " BIQUINHO |";

    // Detecção de mãos
    if (data.leftHandOpen)
        outputFile << " Mão-ESQUERDA-Aberta |";

    if (data.rightHandOpen)
        outputFile << " Mão-DIREITA-Aberta |";

    if (data.bothHandsOpen)
        outputFile << " AMBAS-Mãos-Abertas |";

    outputFile << "\n";
    outputFile.flush();
    std::cout.flush();  // Sincronizar com disco
}

void SessionRecorder::RecordFaceState(const FaceState& state)
{
    if (!isRecording || !outputFile.is_open())
        return;

    outputFile
        << FormatTimestamp()
        << " | CONTROL_STATE";

    // Movimento
    if (state.forward)
        outputFile << " | FRENTE";

    if (state.backward)
        outputFile << " | TRÁS";

    // Rotação
    if (state.turnLeft)
        outputFile << " | GIRAR-ESQUERDA";

    if (state.turnRight)
        outputFile << " | GIRAR-DIREITA";

    // Strafe
    if (state.strafeLeft)
        outputFile << " | STRAFE-ESQUERDA";

    if (state.strafeRight)
        outputFile << " | STRAFE-DIREITA";

    // Modificadores
    if (state.run)
        outputFile << " | CORRER";

    if (state.strafeModifier)
        outputFile << " | STRAFE-MODIFIER";

    // Ações
    if (state.fire)
        outputFile << " | DISPARO";

    if (state.use)
        outputFile << " | USAR";

    if (state.automap)
        outputFile << " | MAPA";

    if (state.pause)
        outputFile << " | PAUSA";

    // Troca de arma
    if (state.weaponNext)
        outputFile << " | PRÓXIMA-ARMA";

    outputFile << "\n";
    outputFile.flush();
    std::cout.flush();  // Sincronizar com disco
{
    return isRecording;
}

std::string SessionRecorder::FormatTimestamp() const
{
    auto elapsed =
        std::chrono::high_resolution_clock::now() -
        sessionStartTime;

    auto total_ms =
        std::chrono::duration_cast<std::chrono::milliseconds>(elapsed).count();

    int minutes = (total_ms / 1000) / 60;
    int seconds = (total_ms / 1000) % 60;
    int milliseconds = total_ms % 1000;

    std::ostringstream oss;
    oss
        << "["
        << std::setfill('0')
        << std::setw(2) << minutes
        << ":"
        << std::setfill('0')
        << std::setw(2) << seconds
        << "."
        << std::setfill('0')
        << std::setw(3) << milliseconds
        << "]";

    return oss.str();
}

std::string SessionRecorder::GenerateFilename() const
{
    auto now =
        std::chrono::system_clock::now();

    auto time_t_now =
        std::chrono::system_clock::to_time_t(now);

    struct tm* timeinfo =
        std::localtime(&time_t_now);

    std::ostringstream oss;
    oss
        << "FaceDoom_"
        << std::put_time(timeinfo, "%Y%m%d_%H%M%S")
        << ".txt";

    return oss.str();
}

void SessionRecorder::WriteHeader()
{
    outputFile
        << "========================================\n"
        << "     FaceDoom Session Recording\n"
        << "========================================\n";

    auto now =
        std::chrono::system_clock::now();

    auto time_t_now =
        std::chrono::system_clock::to_time_t(now);

    struct tm* timeinfo =
        std::localtime(&time_t_now);

    outputFile
        << "Data/Hora: "
        << std::put_time(timeinfo, "%d/%m/%Y %H:%M:%S")
        << "\n";

    outputFile
        << "Formato: [MM:SS:ms] | Tipo de Dados | Eventos Detectados\n"
        << "========================================\n\n";

    outputFile.flush();
}

void SessionRecorder::WriteSummary()
{
    if (!outputFile.is_open())
        return;

    outputFile
        << "\n========================================\n"
        << "           Fim da Sessão\n"
        << "========================================\n"
        << "Total de Frames Registrados: "
        << frameCount
        << "\n";

    auto elapsed =
        std::chrono::high_resolution_clock::now() -
        sessionStartTime;

    auto total_seconds =
        std::chrono::duration_cast<std::chrono::seconds>(elapsed).count();

    outputFile
        << "Duração: "
        << total_seconds
        << " segundos\n";

    outputFile.flush();
}
