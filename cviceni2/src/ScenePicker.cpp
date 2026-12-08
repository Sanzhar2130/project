/**
 * @file ScenePicker.cpp
 * @author Student (login: ZHA0067)
 * @brief Uses stencil IDs and unprojection for scene interaction.
 */
#include "ScenePicker.h"
#include "SceneFactory.h"
#include "ModelFactory.h"
#include <cstdio>
#include <cstdlib>
#include <iostream>
#include <memory>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include "Translation.h"
#include "Rotation.h"
#include "Scale.h"
#include "CompositeTransformation.h"

static float randFloat(float minVal, float maxVal) {
    return minVal + static_cast<float>(std::rand()) / (static_cast<float>(RAND_MAX) / (maxVal - minVal));
}

void ScenePicker::onMouseClick(double x, double y) {
    hasClick = true;
    clickX = x;
    clickY = y;
}

void ScenePicker::update(
    GLFWwindow* window,
    Camera* camera,
    Scene* currentScene,
    size_t sceneIndex,
    const std::vector<Model*>& models,
    const ShaderBundle& shaders,
    GLuint shrekTex,
    GLuint tableTex,
    GLuint ocTex,
    MovingObjectController& movingController
) {
    if (!hasClick || currentScene == nullptr) return;
    hasClick = false;

    int winW, winH, fbW, fbH;
    glfwGetWindowSize(window, &winW, &winH);
    glfwGetFramebufferSize(window, &fbW, &fbH);
    if (winW <= 0 || winH <= 0 || fbW <= 0 || fbH <= 0) return;
    if (clickX < 0 || clickX >= winW || clickY < 0 || clickY >= winH) return;

    GLint x = static_cast<GLint>(clickX * fbW / winW);
    GLint y = fbH - 1 - static_cast<GLint>(clickY * fbH / winH);

    GLfloat depth = 1.0f;
    GLuint stencilID = 0;
    glReadPixels(x, y, 1, 1, GL_DEPTH_COMPONENT, GL_FLOAT, &depth);
    glReadPixels(x, y, 1, 1, GL_STENCIL_INDEX, GL_UNSIGNED_INT, &stencilID);
    std::cout << "Clicked pixel (" << x << ", " << y << "), depth: " << depth
        << ", stencil ID: " << stencilID << std::endl;

    const bool bezierScene = sceneIndex == SceneFactory::BezierSpline;
    if (mode == Mode::Identify || bezierScene) {
        currentScene->selectByID(stencilID);
        if (currentScene->getSelectedObject()) {
            std::cout << "Selected object ID: " << stencilID << std::endl;
        }
        else {
            std::cout << "No object selected (background clicked)." << std::endl;
        }
        return;
    }

    if (mode == Mode::Delete) {
        const auto* clicked = currentScene->getObjectByID(stencilID);
        if (clicked && clicked->isUserAdded()) {
            movingController.removeByObjectID(sceneIndex, stencilID);
            currentScene->removeObjectByID(stencilID);
            std::cout << "Deleted object ID: " << stencilID << std::endl;
        }
        return;
    }

    const bool canPlaceVegetation = sceneIndex == SceneFactory::Forest || sceneIndex == SceneFactory::Shrek;
    const bool classroom = sceneIndex == SceneFactory::Classroom;
    if ((!canPlaceVegetation && !classroom) || camera == nullptr) return;

    if (depth >= 1.0f) return;

    glm::vec4 viewport(0.0f, 0.0f, static_cast<float>(fbW), static_cast<float>(fbH));
    glm::vec3 pos = glm::unProject(glm::vec3(x, y, depth), camera->getViewMatrix(), camera->getProjectionMatrix(), viewport);

    if (mode == Mode::PlaceStatic) {
        auto tr = std::make_shared<CompositeTransformation>();
        DrawableObject* obj = nullptr;

        if (canPlaceVegetation) {
            if (toggleModel) {
                tr->add(std::make_shared<Translation>(pos));
                tr->add(std::make_shared<Rotation>(glm::radians(randFloat(0.0f, 360.0f)), glm::vec3(0.0f, 1.0f, 0.0f)));
                tr->add(std::make_shared<Scale>(randFloat(0.28f, 0.45f)));
                obj = new DrawableObject(models[ModelFactory::Tree], shaders.multiLightShader, tr, glm::vec3(0.15f, 0.55f, 0.15f));
                obj->setIsTree(true);
            }
            else {
                tr->add(std::make_shared<Translation>(pos.x, pos.y + 0.07f, pos.z));
                tr->add(std::make_shared<Scale>(randFloat(0.16f, 0.28f)));
                obj = new DrawableObject(models[ModelFactory::Bush], shaders.multiLightShader, tr, glm::vec3(0.15f, 0.65f, 0.18f));
            }
        }
        else if (classroom) {
            tr->add(std::make_shared<Translation>(pos));
            tr->add(std::make_shared<Rotation>(glm::radians(-90.0f), glm::vec3(1.0f, 0.0f, 0.0f)));
            tr->add(std::make_shared<Scale>(0.3f));
            obj = toggleModel
                ? new DrawableObject(models[ModelFactory::OrangeChair], shaders.textureShader, tr, glm::vec3(1.0f), ocTex)
                : new DrawableObject(models[ModelFactory::Table], shaders.textureShader, tr, glm::vec3(1.0f), tableTex);
        }

        if (obj != nullptr) {
            obj->setUserAdded();
            if (currentScene->addObject(obj)) {
                toggleModel = !toggleModel;
                std::cout << "Placed static object ID: " << obj->getID()
                    << " at [" << pos.x << ", " << pos.y << ", " << pos.z << "]" << std::endl;
            }
        }
        return;
    }

    if (!movingController.hasPendingPointA()) {
        movingController.setPointA(pos);
        std::cout << "Point A set. Click point B..." << std::endl;
        return;
    }

    glm::vec3 pointA = movingController.getPointA();
    movingController.clearPendingPointA();

    auto moveTr = std::make_shared<Translation>(pointA);
    auto tr = std::make_shared<CompositeTransformation>();
    tr->add(moveTr);

    DrawableObject* movingObj = nullptr;
    float speed = 1.8f;

    if (classroom) {
        tr->add(std::make_shared<Rotation>(glm::radians(90.0f), glm::vec3(1.0f, 0.0f, 0.0f)));
        tr->add(std::make_shared<Scale>(0.25f));
        movingObj = new DrawableObject(models[ModelFactory::Shrek], shaders.textureShader, tr, glm::vec3(1.0f), shrekTex);
        speed = 0.65f;
    }
    else {
        tr->add(std::make_shared<Scale>(0.42f));
        movingObj = new DrawableObject(models[ModelFactory::Shrek], shaders.textureShader, tr, glm::vec3(1.0f, 0.35f, 0.15f));
    }

    movingObj->setUserAdded();
    if (currentScene->addObject(movingObj)) {
        movingController.addMovingObject({ sceneIndex, movingObj->getID(), moveTr, pointA, pos, 0.0f, speed, 1 });
        std::cout << "Spawned moving object ID: " << movingObj->getID() << std::endl;
    }
}
