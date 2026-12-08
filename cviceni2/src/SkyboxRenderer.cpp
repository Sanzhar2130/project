/**
 * @file SkyboxRenderer.cpp
 * @author Student (login: ZHA0067)
 * @brief Draws the scene skybox using a cubemap.
 */
#include "SkyboxRenderer.h"

void SkyboxRenderer::render(ShaderProgram* skyboxShader, GLuint skyboxTex, Model* skyboxModel) {
    if (!skyboxShader || !skyboxModel || !skyboxTex) return;

    glDepthFunc(GL_LEQUAL);
    glStencilFunc(GL_ALWAYS, 0, 0xFF);

    skyboxShader->use();
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_CUBE_MAP, skyboxTex);
    skyboxShader->setUniform("skybox", 0);

    skyboxModel->draw();

    glDepthFunc(GL_LESS);
}
