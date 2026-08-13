#ifndef SESSIONRECORDER_H
#define SESSIONRECORDER_H

#include <fstream>
#include <chrono>
#include <string>
#include "FaceData.h"
#include "FaceState.h"

class SessionRecorder
{
public:
    SessionRecorder();
    ~SessionRecorder();

    // Inicia uma nova sessão de gravação
    bool StartSession(const std::string& filename = "");

    // Encerra a sessão de gravação
    void EndSession();

    // Grava dados brutos detectados pelo rastreador facial
    void RecordFrameData(const FaceData& data);

    // Grava estado das ações mapeadas para o Doom
    void RecordFaceState(const FaceState& state);

    // Verifica se a sessão está ativa
    bool IsRecording() const;

private:
    std::ofstream outputFile;
    std::chrono::time_point<std::chrono::high_resolution_clock> sessionStartTime;
    int frameCount;
    bool isRecording;

    // Formata timestamp no formato [MM:SS:ms]
    std::string FormatTimestamp() const;

    // Gera nome do arquivo com data/hora se não for fornecido
    std::string GenerateFilename() const;

    // Escreve cabeçalho da sessão
    void WriteHeader();

    // Escreve resumo final da sessão
    void WriteSummary();
};

#endif
