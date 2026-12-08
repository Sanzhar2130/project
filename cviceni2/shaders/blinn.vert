/**
 * @file blinn.vert
 * @author Student (login: ZHA0067)
 * @brief Transforms vertices and normals for Blinn-Phong lighting.
 */
#version 330 core

layout (location = 0) in vec3 localPos;
layout (location = 1) in vec3 localNormal;

uniform mat4 modelMatrix;
uniform mat4 viewMatrix;
uniform mat4 projectionMatrix;

out vec3 worldPosition;
out vec3 worldNormal;

void main(void)
{
    vec4 worldPos4 = modelMatrix * vec4(localPos, 1.0);
    worldPosition = worldPos4.xyz / worldPos4.w;

    mat3 normalMatrix = transpose(inverse(mat3(modelMatrix)));
    worldNormal = normalize(normalMatrix * localNormal);

    gl_Position = projectionMatrix * viewMatrix * worldPos4;
}
