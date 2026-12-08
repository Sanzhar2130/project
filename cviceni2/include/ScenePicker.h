/**
 * @file ScenePicker.h
 * @author Student (login: ZHA0067)
 * @brief Controller for picking, placing, and deleting scene objects.
 */
#pragma once

#include <vector>
#include <glad/gl.h>
#include <GLFW/glfw3.h>
#include "Scene.h"
#include "Model.h"
#include "ShaderProgram.h"
#include "Camera.h"
#include "MovingObjectController.h"

struct ShaderBundle;

class ScenePicker {
public:
    enum class Mode { Identify, PlaceStatic, PlaceMoving, Delete };

private:
    Mode mode = Mode::Identify;
    bool hasClick = false;
    bool toggleModel = true;
    double clickX = 0.0;
    double clickY = 0.0;

public:
    void setMode(Mode newMode) { mode = newMode; }
    void onMouseClick(double x, double y);

    void update(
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
    );
};
