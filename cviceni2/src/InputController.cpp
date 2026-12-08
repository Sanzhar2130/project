/**
 * @file InputController.cpp
 * @author Student (login: ZHA0067)
 * @brief Handles camera controls, scene selection, and object interaction.
 */
#include "InputController.h"
#include "SceneFactory.h"
#include <iostream>
#include <glm/glm.hpp>

void InputController::processContinuousInput(GLFWwindow* window, Camera* camera, float deltaTime) {
    if (!camera) return;
    float speed = 3.0f * deltaTime;
    if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS) camera->moveForward(speed);
    if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS) camera->moveBackward(speed);
    if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS) camera->moveLeft(speed);
    if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS) camera->moveRight(speed);
}

void InputController::onMouseButton(GLFWwindow* window, int button, int action, ScenePicker& picker) {
    if (button != GLFW_MOUSE_BUTTON_RIGHT && button != GLFW_MOUSE_BUTTON_LEFT) return;

    if (action == GLFW_PRESS) {
        isMousePressed = true;
        double xpos, ypos;
        glfwGetCursorPos(window, &xpos, &ypos);
        lastX = xpos;
        lastY = ypos;

        if (button == GLFW_MOUSE_BUTTON_LEFT) {
            picker.onMouseClick(xpos, ypos);
        }
    }
    else if (action == GLFW_RELEASE) {
        isMousePressed = false;
    }
}

void InputController::onMouseMove(double xpos, double ypos, Camera* camera) {
    if (!isMousePressed) {
        lastX = xpos;
        lastY = ypos;
        return;
    }

    float xoffset = static_cast<float>(xpos - lastX);
    float yoffset = static_cast<float>(lastY - ypos);
    lastX = xpos;
    lastY = ypos;

    if (camera) camera->handleMouseMovement(xoffset, yoffset);
}

void InputController::onKeyboard(
    GLFWwindow* window,
    int key,
    int action,
    Camera* camera,
    const std::vector<Scene*>& scenes,
    size_t& activeSceneIndex,
    ScenePicker& picker,
    MovingObjectController& movingController,
    LightController& lightController,
    BezierTranslation* bezierTranslation
) {
    if (bezierTranslation && (action == GLFW_PRESS || action == GLFW_REPEAT)) {
        Scene* scene = scenes[activeSceneIndex];
        const auto& points = bezierTranslation->getControlPoints();
        const GLuint id = scene->getSelectedID();
        if (key == GLFW_KEY_C && action == GLFW_PRESS) {
            using Continuity = BezierTranslation::Continuity;
            const Continuity mode = bezierTranslation->getContinuity();
            Continuity nextMode = Continuity::C0;
            if (mode == Continuity::C0) nextMode = Continuity::G1;
            else if (mode == Continuity::G1) nextMode = Continuity::C1;

            bezierTranslation->setContinuity(nextMode);
            const char* names[] = { "C0", "G1", "C1" };
            std::cout << "Bezier continuity: " << names[static_cast<int>(nextMode)] << std::endl;
        }
        else if (id >= 1 && id <= points.size()) {
            const float step = 0.12f;
            glm::vec3 offset(0.0f);
            switch (key) {
                case GLFW_KEY_LEFT:      offset.x = -step; break;
                case GLFW_KEY_RIGHT:     offset.x =  step; break;
                case GLFW_KEY_DOWN:      offset.y = -step; break;
                case GLFW_KEY_UP:        offset.y =  step; break;
                case GLFW_KEY_PAGE_DOWN: offset.z = -step; break;
                case GLFW_KEY_PAGE_UP:   offset.z =  step; break;
            }
            if (offset != glm::vec3(0.0f)) {
                bezierTranslation->moveControlPoint(id - 1, offset);
            }
        }
    }

    if (action != GLFW_PRESS) return;

    if (key == GLFW_KEY_ESCAPE) {
        glfwSetWindowShouldClose(window, GLFW_TRUE);
    }
    else if ((key >= GLFW_KEY_1 && key <= GLFW_KEY_9) || key == GLFW_KEY_0 || key == GLFW_KEY_F1) {
        size_t idx = SceneFactory::BezierSpline;
        if (key == GLFW_KEY_0) idx = SceneFactory::NightForest;
        else if (key != GLFW_KEY_F1) idx = SceneFactory::Triangle + static_cast<size_t>(key - GLFW_KEY_1);
        if (camera && idx < scenes.size() && scenes[idx] != nullptr) {
            if (activeSceneIndex != idx) movingController.clearPendingPointA();
            activeSceneIndex = idx;
            std::cout << "Switched to scene: " << scenes[idx]->getName() << std::endl;

            if (idx == SceneFactory::BezierSpline) {
                std::cout << "Left click: select point | Arrows: move in X/Y | Page Up/Down: move in Z" << std::endl;
                std::cout << "C: cycle continuity (C0, G1, C1)" << std::endl;
            }

            const auto pose = SceneFactory::getInitialCameraPose(idx);
            camera->setPose(pose.position, pose.alpha, pose.fi);
        }
    }
    else if (key == GLFW_KEY_I) {
        picker.setMode(ScenePicker::Mode::Identify);
        movingController.clearPendingPointA();
        std::cout << "Mode: Identify objects" << std::endl;
    }
    else if (key == GLFW_KEY_DELETE) {
        picker.setMode(ScenePicker::Mode::Delete);
        movingController.clearPendingPointA();
        std::cout << "Mode: Delete added objects by clicking" << std::endl;
    }
    else if (key == GLFW_KEY_B) {
        picker.setMode(ScenePicker::Mode::PlaceStatic);
        movingController.clearPendingPointA();
        std::cout << "Mode: Place static object" << std::endl;
    }
    else if (key == GLFW_KEY_M) {
        picker.setMode(ScenePicker::Mode::PlaceMoving);
        movingController.clearPendingPointA();
        std::cout << "Mode: Place moving model" << std::endl;
    }
    else if (key == GLFW_KEY_F && activeSceneIndex == SceneFactory::NightForest) {
        lightController.toggleFlashlight();
        std::cout << "Flashlight: " << (lightController.isFlashlightEnabled() ? "ON" : "OFF") << std::endl;
    }
    else if (key == GLFW_KEY_G && activeSceneIndex == SceneFactory::NightForest) {
        lightController.cycleSpotFalloffMode();
        const char* modeNames[] = { "Hard edge", "Smooth falloff" };
        std::cout << "Spot falloff mode: " << modeNames[lightController.getSpotFalloffMode()] << std::endl;
    }
}
