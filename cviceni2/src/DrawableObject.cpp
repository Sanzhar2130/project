/**
 * @file DrawableObject.cpp
 * @author Student (login: ZHA0067)
 * @brief Implementation of DrawableObject rendering using Transformation getters.
 */
#include "DrawableObject.h"
#include <cstddef>

DrawableObject::DrawableObject(Model* m, ShaderProgram* sp,
    std::shared_ptr<Transformation> t,
    const glm::vec3& c,
    GLuint texID,
    GLuint objectID)
    : model(m), shaderProgram(sp), transformation(t), color(c), textureID(texID), id(objectID) {}

DrawableObject::DrawableObject(Model* m, ShaderProgram* sp, const std::vector<InstanceData>& instances)
    : DrawableObject(m, sp) {
    if (!model) return;

    instanceCount = static_cast<GLsizei>(instances.size());
    instanceVAO = model->createVertexArray();
    glBindVertexArray(instanceVAO);

    glGenBuffers(1, &instanceVBO);
    glBindBuffer(GL_ARRAY_BUFFER, instanceVBO);
    glBufferData(GL_ARRAY_BUFFER, instances.size() * sizeof(InstanceData), instances.data(), GL_STATIC_DRAW);

    for (GLuint column = 0; column < 4; ++column) {
        const GLuint location = 3 + column;
        const auto offset = offsetof(InstanceData, modelMatrix) + column * sizeof(glm::vec4);
        glEnableVertexAttribArray(location);
        glVertexAttribPointer(location, 4, GL_FLOAT, GL_FALSE, sizeof(InstanceData),
                              reinterpret_cast<const void*>(offset));
        glVertexAttribDivisor(location, 1);
    }

    glEnableVertexAttribArray(7);
    glVertexAttribPointer(7, 3, GL_FLOAT, GL_FALSE, sizeof(InstanceData),
                          reinterpret_cast<const void*>(offsetof(InstanceData, color)));
    glVertexAttribDivisor(7, 1);

    glBindVertexArray(0);
    glBindBuffer(GL_ARRAY_BUFFER, 0);
}

DrawableObject::~DrawableObject() {
    if (instanceVAO != 0) glDeleteVertexArrays(1, &instanceVAO);
    if (instanceVBO != 0) glDeleteBuffers(1, &instanceVBO);
}

void DrawableObject::draw() const {
    if (!model || !shaderProgram) return;

    shaderProgram->use();

    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, textureID);
    if (textureID != 0) {
        shaderProgram->setUniform("textureUnitID", 0);
    }
    shaderProgram->setUniform("useTexture", (textureID != 0) ? 1 : 0);


    glm::mat4 modelMat = transformation ? transformation->getMatrix() : glm::mat4(1.0f);
    shaderProgram->setUniform("modelMatrix", modelMat);

    shaderProgram->setUniform("uColor", color);
    shaderProgram->setUniform("isTree", isTree ? 1 : 0);
    shaderProgram->setUniform("useInstancing", instanceVAO != 0 ? 1 : 0);

    glStencilFunc(GL_ALWAYS, id, 0xFF);

    if (instanceVAO != 0) {
        glBindVertexArray(instanceVAO);
        glDrawArraysInstanced(GL_TRIANGLES, 0, model->getVertexCount(), instanceCount);
        glBindVertexArray(0);
    }
    else {
        model->draw();
    }

    glUseProgram(0);
}
