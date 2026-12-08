/**
 * @file SkyboxRenderer.h
 * @author Student (login: ZHA0067)
 * @brief Renderer for cubemap skyboxes.
 */
#pragma once

#include <glad/gl.h>
#include "ShaderProgram.h"
#include "Model.h"

class SkyboxRenderer {
public:
    void render(ShaderProgram* skyboxShader, GLuint skyboxTex, Model* skyboxModel);
};
