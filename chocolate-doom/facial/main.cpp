#include "includes/Camera.h"
#include "includes/FaceTracker.h"
#include "includes/Gesture.h"
#include "includes/DoomInput.h"
#include "includes/SessionRecorder.h"

#include <opencv2/opencv.hpp>

#include <iostream>
#include <chrono>

int main()
{
    std::cout
        << "=============================\n"
        << "        FaceDoom 93\n"
        << "=============================\n";

    // ---------------------------------------------------------
    // Camera
    // ---------------------------------------------------------

    Camera camera;

    if (!camera.open(0))
    {
        std::cerr
            << "Nao foi possivel abrir a camera.\n";

        return 1;
    }

    // ---------------------------------------------------------
    // Face tracker
    // ---------------------------------------------------------

    FaceTracker tracker;

    if (!tracker.initialize())
    {
        std::cerr
            << "Falha ao inicializar FaceTracker.\n";

        return 1;
    }

    // ---------------------------------------------------------
    // Gesture
    // ---------------------------------------------------------

    Gesture gesture;

    // ---------------------------------------------------------
    // Doom input
    // ---------------------------------------------------------

    DoomInput doom;

    // ---------------------------------------------------------
    // Session Recorder
    // ---------------------------------------------------------

    SessionRecorder recorder;

    if (!recorder.StartSession())
    {
        std::cerr
            << "Falha ao iniciar gravacao de sessao.\n";

        return 1;
    }

    // ---------------------------------------------------------
    // Window
    // ---------------------------------------------------------

    cv::namedWindow(
        "FaceDoom",
        cv::WINDOW_NORMAL
    );

    std::cout
        << "\nControles faciais ativos.\n"
        << "ESC na janela da camera encerra.\n"
        << "Sessao sendo gravada em: recordings/\n\n";

    // ---------------------------------------------------------
    // Main loop
    // ---------------------------------------------------------

    while (true)
    {
        cv::Mat frame =
            camera.capture();

        if (frame.empty())
        {
            std::cerr
                << "Frame vazio.\n";

            break;
        }

        // -----------------------------------------------------
        // 1. Camera -> FaceData
        // -----------------------------------------------------

        FaceData data =
            tracker.Process(frame);

        // -----------------------------------------------------
        // 2. FaceData -> FaceState
        // -----------------------------------------------------

        FaceState state =
            gesture.Process(data);

        // -----------------------------------------------------
        // 3. FaceState -> Doom
        // -----------------------------------------------------

        doom.Update(state);

        // -----------------------------------------------------
        // 4. Recording Session Data
        // -----------------------------------------------------

        recorder.RecordFrameData(data);
        recorder.RecordFaceState(state);

        // -----------------------------------------------------
        // Debug
        // -----------------------------------------------------

        int y = 60;

        auto drawState =
            [&](const std::string& name, bool value)
        {
            std::string text =
                name + ": " +
                (value ? "ON" : "OFF");

            cv::putText(
                frame,
                text,
                cv::Point(20, y),
                cv::FONT_HERSHEY_SIMPLEX,
                0.55,
                value
                    ? cv::Scalar(0,255,0)
                    : cv::Scalar(150,150,150),
                1
            );

            y += 22;
        };

        drawState(
            "Forward",
            state.forward
        );

        drawState(
            "Backward",
            state.backward
        );

        drawState(
            "Turn Left",
            state.turnLeft
        );

        drawState(
            "Turn Right",
            state.turnRight
        );

        drawState(
            "Strafe Left",
            state.strafeLeft
        );

        drawState(
            "Strafe Right",
            state.strafeRight
        );

        drawState(
            "Fire",
            state.fire
        );

        drawState(
            "Run",
            state.run
        );

        // -----------------------------------------------------
        // Mostrar
        // -----------------------------------------------------

        cv::imshow(
            "FaceDoom",
            frame
        );

        // -----------------------------------------------------
        // ESC
        // -----------------------------------------------------

        int key =
            cv::waitKey(1);

        if (key == 27)
    recorder.EndSession();

            break;
    }

    // ---------------------------------------------------------
    // Finalização
    // ---------------------------------------------------------

    camera.close();

    cv::destroyAllWindows();

    return 0;
}