/**
 * @file DrawableObject.h
 * @author Student (login: ZHA0067)
 * @brief Declaration of visual entity associating Model, ShaderProgram, and Transformation.
 */
#pragma once

#include <glad/gl.h>
#include <glm/glm.hpp>
#include <memory>
#include <vector>
#include "Model.h"
#include "ShaderProgram.h"
#include "Transformation.h"

struct InstanceData {
    glm::mat4 modelMatrix;
    glm::vec3 color;
};

class DrawableObject {
private:
    Model* model;
    ShaderProgram* shaderProgram;
    std::shared_ptr<Transformation> transformation;
    glm::vec3 color;
    GLuint textureID;
    GLuint id;
    bool isTree = false;
    bool userAdded = false;
    GLuint instanceVAO = 0;
    GLuint instanceVBO = 0;
    GLsizei instanceCount = 0;


public:
    DrawableObject(Model* m, ShaderProgram* sp,
        std::shared_ptr<Transformation> t = nullptr,
        const glm::vec3& c = glm::vec3(1.0f),
        GLuint texID = 0, 
        GLuint objectID = 0);
    DrawableObject(Model* m, ShaderProgram* sp, const std::vector<InstanceData>& instances);
    ~DrawableObject();

    DrawableObject(const DrawableObject&) = delete;
    DrawableObject& operator=(const DrawableObject&) = delete;

    void draw() const;

    void setTransformation(std::shared_ptr<Transformation> t) { transformation = t; }
    std::shared_ptr<Transformation> getTransformation() const { return transformation; }

    void setColor(const glm::vec3& c) { color = c; }
    glm::vec3 getColor() const { return color; }

    void setID(GLuint newID) { id = newID; }
    GLuint getID() const { return id; }

    void setIsTree(bool val) { isTree = val; }
    void setUserAdded() { userAdded = true; }
    bool isUserAdded() const { return userAdded; }
};
