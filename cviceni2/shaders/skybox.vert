/**
 * @file skybox.vert
 * @author Student (login: ZHA0067)
 * @brief Transforms skybox vertices and supplies cubemap directions.
 */
#version 330 core

layout (location = 0) in vec3 localPos;

out vec3 TexCoords;

uniform mat4 viewMatrix;
uniform mat4 projectionMatrix;

void main() {
    TexCoords = localPos;
    mat4 view = mat4(mat3(viewMatrix));
    vec4 pos = projectionMatrix * view * vec4(localPos, 1.0); 
    gl_Position = pos.xyww;
}