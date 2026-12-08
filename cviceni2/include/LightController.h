/**
 * @file LightController.h
 * @author Student (login: ZHA0067)
 * @brief Controller for scene lights and the camera flashlight.
 */
#pragma once

#include <cstddef>
#include <vector>
#include "Light.h"
#include "ShaderProgram.h"
#include "Camera.h"

class LightController {
private:
    std::vector<Light> lights;
    bool flashlightEnabled = true;
    int spotFalloffMode = 1;
    void uploadLights(ShaderProgram* shader, Camera* camera) const;

public:
    static constexpr size_t MAX_LIGHTS = 16;

    void clearLights();
    size_t addLight(const Light& light);
    Light* getLight(size_t index);
    size_t getLightCount() const;

    void toggleFlashlight();
    bool isFlashlightEnabled() const;

    void setSpotFalloffMode(int mode);
    void cycleSpotFalloffMode();
    int getSpotFalloffMode() const;

    void update(size_t sceneIndex, ShaderProgram* multiLightShader, Camera* camera);
};
