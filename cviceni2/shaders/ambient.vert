/**
 * @file ambient.vert
 * @author Student (login: ZHA0067)
 * @brief Transforms vertices for the ambient lighting shader.
 */
#version 330 core

layout (location = 0) in vec3 localPos;

uniform mat4 modelMatrix;
uniform mat4 viewMatrix;
uniform mat4 projectionMatrix;

void main(void) {
    gl_Position = projectionMatrix * viewMatrix * modelMatrix * vec4(localPos, 1.0);
}
