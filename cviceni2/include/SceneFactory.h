/**
 * @file SceneFactory.h
 * @author Student (login: ZHA0067)
 * @brief Factory for building all application scenes.
 */
#pragma once

#include <cstddef>
#include <vector>
#include <memory>
#include <glad/gl.h>
#include <glm/glm.hpp>

#include "Scene.h"
#include "Model.h"
#include "ShaderFactory.h"
#include "Rotation.h"
#include "BezierTranslation.h"

struct SceneBuildContext {
    const std::vector<Model*>& models;
    const ShaderBundle& shaders;
};

struct SceneBuildResult {
    std::vector<Scene*> scenes;

    std::shared_ptr<Rotation> triRotLocal;
    std::shared_ptr<Rotation> triRotOrbit;

    std::shared_ptr<Rotation> sunSelfRotation;
    std::shared_ptr<Rotation> earthOrbitRotation;
    std::shared_ptr<Rotation> earthSelfRotation;
    std::shared_ptr<Rotation> moonOrbitRotation;
    std::shared_ptr<Rotation> moonSelfRotation;

    std::shared_ptr<Rotation> rocketOrbitRotation;
    std::shared_ptr<Rotation> rocketSelfRotation;

    std::shared_ptr<BezierTranslation> bezierTranslation;


    GLuint skyboxTex = 0;
    GLuint shrekTex = 0;
    GLuint tableTex = 0;
    GLuint ocTex = 0;
    GLuint nightSkyboxTex = 0;
    GLuint rocketTex = 0;

};

class SceneFactory {
public:
    enum Index : std::size_t {
        Triangle,
        Sphere,
        Forest,
        LoginModel,
        SolarSystem,
        Clock,
        LightingModels,
        Shrek,
        Classroom,
        NightForest,
        BezierSpline,
        Count
    };

    struct CameraPose {
        glm::vec3 position;
        float alpha = glm::radians(90.0f);
        float fi = glm::radians(-90.0f);
    };

    static CameraPose getInitialCameraPose(std::size_t sceneIndex);

    struct NightForestFirefly {
        glm::vec3 position;
        glm::vec3 color;
        float intensity;
    };

    inline static const NightForestFirefly nightForestFireflies[] = {
        {{-2.2f, 0.65f,  2.0f}, {1.00f, 0.85f, 0.15f}, 2.2f},
        {{ 1.7f, 0.90f,  1.3f}, {1.00f, 0.55f, 0.10f}, 2.2f},
        {{ 0.3f, 1.15f, -1.7f}, {1.00f, 0.75f, 0.12f}, 2.1f},
        {{-4.2f, 0.80f, -3.0f}, {1.00f, 0.45f, 0.08f}, 2.2f},
        {{ 4.5f, 1.00f, -5.0f}, {1.00f, 0.90f, 0.20f}, 2.1f},
        {{1.0f, 0.8f, 4.0f}, {0.15f, 0.45f, 1.0f}, 3.0f}
    };

    static SceneBuildResult createDefaultScenes(const SceneBuildContext& ctx);
};
