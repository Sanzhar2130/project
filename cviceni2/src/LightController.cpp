/**
 * @file LightController.cpp
 * @author Student (login: ZHA0067)
 * @brief Configures scene lights and uploads them to shaders.
 */
#include "LightController.h"
#include "SceneFactory.h"
#include <algorithm>
#include <string>

void LightController::clearLights() {
    lights.clear();
}

size_t LightController::addLight(const Light& light) {
    if (lights.size() >= MAX_LIGHTS) {
        return lights.size() - 1;
    }
    lights.push_back(light);
    return lights.size() - 1;
}

Light* LightController::getLight(size_t index) {
    if (index >= lights.size()) return nullptr;
    return &lights[index];
}

size_t LightController::getLightCount() const {
    return lights.size();
}

void LightController::toggleFlashlight() {
    flashlightEnabled = !flashlightEnabled;
}

bool LightController::isFlashlightEnabled() const {
    return flashlightEnabled;
}

void LightController::setSpotFalloffMode(int mode) {
    spotFalloffMode = mode;
}

void LightController::cycleSpotFalloffMode() {
    spotFalloffMode = (spotFalloffMode + 1) % 2;
}

int LightController::getSpotFalloffMode() const {
    return spotFalloffMode;
}

void LightController::uploadLights(ShaderProgram* shader, Camera* camera) const {
    if (!shader || !camera) return;

    shader->use();
    shader->setUniform("cameraPosition", camera->getPosition());
    shader->setUniform("spotFalloffMode", spotFalloffMode);

    int count = static_cast<int>(std::min(lights.size(), MAX_LIGHTS));
    shader->setUniform("numberOfLights", count);

    for (int i = 0; i < count; ++i) {
        const Light& l = lights[i];
        std::string prefix = "lights[" + std::to_string(i) + "].";

        shader->setUniform(prefix + "type", static_cast<int>(l.type));
        shader->setUniform(prefix + "enabled", l.enabled ? 1 : 0);
        shader->setUniform(prefix + "position", l.position);
        shader->setUniform(prefix + "direction", l.direction);
        shader->setUniform(prefix + "color", l.color);
        shader->setUniform(prefix + "constant", l.constant);
        shader->setUniform(prefix + "linear", l.linear);
        shader->setUniform(prefix + "quadratic", l.quadratic);
        shader->setUniform(prefix + "cutOff", l.cutOff);
        shader->setUniform(prefix + "outerCutOff", l.outerCutOff);
    }
}

void LightController::update(size_t sceneIndex, ShaderProgram* multiLightShader, Camera* camera) {
    if (!camera || !multiLightShader ||
        (sceneIndex != SceneFactory::Forest && sceneIndex != SceneFactory::Shrek && sceneIndex != SceneFactory::NightForest)) return;

    clearLights();

    if (sceneIndex == SceneFactory::Forest) {
        addLight(Light::createDirectional(
            glm::vec3(-0.35f, -0.75f, -0.45f),
            glm::vec3(0.95f, 0.95f, 0.9f)
        ));
    }
    else if (sceneIndex == SceneFactory::NightForest) {
        Light flashlight = Light::createSpot(
            camera->getPosition(),
            camera->getDirection(),
            glm::vec3(1.0f, 0.97f, 0.90f),
            12.5f,
            20.0f,
            1.0f, 0.045f, 0.0075f
        );
        flashlight.enabled = flashlightEnabled;
        addLight(flashlight);

        addLight(Light::createDirectional(
            glm::vec3(-0.35f, -0.75f, 0.45f),
            glm::vec3(0.14f, 0.18f, 0.32f)
        ));

        for (const auto& firefly : SceneFactory::nightForestFireflies) {
            addLight(Light::createPoint(
                firefly.position,
                firefly.color * firefly.intensity,
                1.0f, 0.22f, 0.5f
            ));
        }
	}
	else if (sceneIndex == SceneFactory::Shrek) {
		addLight(Light::createDirectional(
			glm::vec3(-0.35f, -0.75f, -0.45f),
			glm::vec3(0.95f, 0.95f, 0.9f)
		));
	}

    uploadLights(multiLightShader, camera);
}
