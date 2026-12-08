/**
 * @file Light.h
 * @author Student (login: ZHA0067)
 * @brief Light types and parameters for scene lighting.
 */
#pragma once

#include <glm/glm.hpp>

enum class LightType : int {
    Point = 0,
    Directional = 1,
    Spot = 2
};

struct Light {
    LightType type = LightType::Point;
    bool enabled = true;

    glm::vec3 position = glm::vec3(0.0f);
    glm::vec3 direction = glm::vec3(0.0f, -1.0f, 0.0f);
    glm::vec3 color = glm::vec3(1.0f);

    float constant = 1.0f;
    float linear = 0.09f;
    float quadratic = 0.032f;

    float cutOff = glm::cos(glm::radians(12.5f));
    float outerCutOff = glm::cos(glm::radians(17.5f));

    static Light createPoint(
        const glm::vec3& pos,
        const glm::vec3& col,
        float c = 1.0f, float l = 0.09f, float q = 0.032f
    ) {
        Light light;
        light.type = LightType::Point;
        light.position = pos;
        light.color = col;
        light.constant = c;
        light.linear = l;
        light.quadratic = q;
        return light;
    }

    static Light createDirectional(
        const glm::vec3& dir,
        const glm::vec3& col
    ) {
        Light light;
        light.type = LightType::Directional;
        light.direction = glm::normalize(dir);
        light.color = col;
        return light;
    }

    static Light createSpot(
        const glm::vec3& pos,
        const glm::vec3& dir,
        const glm::vec3& col,
        float innerDeg = 12.5f,
        float outerDeg = 17.5f,
        float c = 1.0f, float l = 0.09f, float q = 0.032f
    ) {
        Light light;
        light.type = LightType::Spot;
        light.position = pos;
        light.direction = glm::normalize(dir);
        light.color = col;
        light.cutOff = glm::cos(glm::radians(innerDeg));
        light.outerCutOff = glm::cos(glm::radians(outerDeg));
        light.constant = c;
        light.linear = l;
        light.quadratic = q;
        return light;
    }
};

