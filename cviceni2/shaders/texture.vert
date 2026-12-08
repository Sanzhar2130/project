/**
 * @file texture.vert
 * @author Student (login: ZHA0067)
 * @brief Transforms textured vertices and passes UV coordinates.
 */
#version 330 core

layout (location = 0) in vec3 localPos;
layout (location = 1) in vec3 localNormal;
layout (location = 2) in vec2 uvAttr;

uniform mat4 modelMatrix;
uniform mat4 viewMatrix;
uniform mat4 projectMatrix;

out vec3 worldPosition;
out vec3 worldNormal;
out vec2 uv;

void main(void)
{
    vec4 worldPos4 = modelMatrix * vec4(localPos, 1.0);
    worldPosition = worldPos4.xyz / worldPos4.w;

    mat3 normalMatrix = transpose(inverse(mat3(modelMatrix)));
    worldNormal = normalMatrix * localNormal;

    uv = uvAttr;

    gl_Position = projectMatrix * viewMatrix * worldPos4;
}