#include "includes/Camera.h"
#include "includes/FaceTracker.h"
#include "includes/Gesture.h"
#include "includes/DoomInput.h"
#include "includes/MovementLogger.h"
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

    Camera camera;
    if (!camera.open(0))
    {
        std::cerr << "Nao foi possivel abrir a camera.\n";
        return 1;
    }

    FaceTracker tracker;
    if (!tracker.initialize())
    {
        std::cerr << "Falha ao inicializar FaceTracker.\n";
        return 1;
    }

    Gesture gesture;
    DoomInput doom;
    MovementLogger movementLogger;
    SessionLogger sessionLogger("face_doom_session.txt");
    sessionLogger.start();

    cv::namedWindow("FaceDoom", cv::WINDOW_NORMAL);

    std::cout << "\nControles faciais ativos.\n";
    std::cout << "ESC na janela da camera encerra.\n\n";

    while (true)
    {
        cv::Mat frame = camera.capture();

        if (frame.empty())
        {
            std::cerr << "Frame vazio.\n";
            break;
        }

        try
        {
            FaceData data = tracker.Process(frame);
            movementLogger.Update(data);

            FaceState state = gesture.Process(data);
            sessionLogger.recordFrame(data);
            sessionLogger.recordGesture(state);

            doom.Update(state);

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

            cv::imshow("FaceDoom", frame);
        }
        catch (const cv::Exception& e)
        {
            std::cerr << "[OpenCV Error]: " << e.what() << "\n";
            continue;
        }
        catch (const std::exception& e)
        {
            std::cerr << "[Std Error]: " << e.what() << "\n";
            continue;
        }

        int key = cv::waitKey(1);
        if (key == 27)
            break;
    }

    sessionLogger.finish();
    camera.close();
    cv::destroyAllWindows();
    return 0;
}