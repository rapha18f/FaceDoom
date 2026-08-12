#include "includes/Camera.h"
#include "includes/FaceTracker.h"
#include "includes/Gesture.h"
#include "includes/DoomInput.h"
#include "includes/SessionLogger.h"

#include <opencv2/opencv.hpp>
#include <iostream>
#include <chrono>

int main()
{
    std::cout
        << "=============================\n"
        << "        FaceDoom \n"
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
    // Session Logger
    // ---------------------------------------------------------

    SessionLogger logger("face_doom_session.txt");
    logger.StartSession();

    // ---------------------------------------------------------
    // Window
    // ---------------------------------------------------------

    cv::namedWindow(
        "FaceDoom",
        cv::WINDOW_NORMAL
    );

    std::cout
        << "\nControles faciais ativos.\n"
        << "ESC na janela da camera encerra.\n\n";

    // ---------------------------------------------------------
    // Main loop
    // ---------------------------------------------------------

    int frameCounter = 0;

    while (true)
    {
        cv::Mat frame = camera.capture();

        if (frame.empty())
        {
            std::cerr << "Frame vazio.\n";
            break;
        }

        frameCounter++;
        FaceData data;
        FaceState state;

        try
        {
            // 1. Camera -> FaceData
            data = tracker.Process(frame);

            // 2. FaceData -> FaceState
            state = gesture.Process(data);

            // 3. FaceState -> Doom
            doom.Update(state);

            // 4. Log the session
            logger.LogFrame(frameCounter, data, state);
        }
        catch (const cv::Exception& e)
        {
            std::cerr << "[OpenCV Error]: " << e.what() << "\n";
            continue; // Se der erro de ROI ou memória no OpenCV, ignora este frame e continua rodando
        }
        catch (const std::exception& e)
        {
            std::cerr << "[Std Error]: " << e.what() << "\n";
            continue;
        }

        // -----------------------------------------------------
        // Debug
        // -----------------------------------------------------

        int y = 60;

        auto drawState = [&](const std::string& name, bool value)
        {
            std::string text = name + ": " + (value ? "ON" : "OFF");

            cv::putText(
                frame,
                text,
                cv::Point(20, y),
                cv::FONT_HERSHEY_SIMPLEX,
                0.55,
                value ? cv::Scalar(0, 255, 0) : cv::Scalar(150, 150, 150),
                1
            );

            y += 22;
        };

        drawState("Forward", state.forward);
        drawState("Backward", state.backward);
        drawState("Turn Left", state.turnLeft);
        drawState("Turn Right", state.turnRight);
        drawState("Strafe Left", state.strafeLeft);
        drawState("Strafe Right", state.strafeRight);
        drawState("Fire", state.fire);
        drawState("Run", state.run);
        drawState("Use (Space)", state.use);
        drawState("Automap (Tab)", state.automap);
        drawState("Pause (Esc)", state.pause);
        drawState("Next Weapon", state.weaponNext);

        // -----------------------------------------------------
        // Mostrar
        // -----------------------------------------------------

        cv::imshow("FaceDoom", frame);

        // -----------------------------------------------------
        // ESC
        // -----------------------------------------------------

        int key = cv::waitKey(1);

        if (key == 27)
            break;
    }

    // ---------------------------------------------------------
    // Encerrar sessão
    // ---------------------------------------------------------

    logger.EndSession();
    std::cout << "\nSessao encerrada. Dados salvos em face_doom_session.txt\n";

    return 0;
}