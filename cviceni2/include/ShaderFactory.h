/**
 * @file ShaderFactory.h
 * @author Student (login: ZHA0067)
 * @brief Factory for creating shader programs used in the application.
 */
#pragma once

#include <vector>
#include "ShaderProgram.h"

struct ShaderBundle {
    std::vector<ShaderProgram*> allShaders;
    ShaderProgram* vertexColorShader = nullptr;
    ShaderProgram* normalColorShader = nullptr;
    ShaderProgram* uniformColorShader = nullptr;
    ShaderProgram* clockShader = nullptr;
    ShaderProgram* ambientShader = nullptr;
    ShaderProgram* lambertShader = nullptr;
    ShaderProgram* phongShader = nullptr;
    ShaderProgram* blinnShader = nullptr;
    ShaderProgram* blinnColorShader = nullptr;
    ShaderProgram* textureShader = nullptr;
    ShaderProgram* skyboxShader = nullptr;
	ShaderProgram* multiLightShader = nullptr;
};

class ShaderFactory {
public:
    static ShaderBundle createDefaultShaders();
};
