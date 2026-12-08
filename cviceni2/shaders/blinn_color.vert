/**
 * @file blinn_color.vert
 * @author Student (login: ZHA0067)
 * @brief Transforms vertices, normals, and colors for Blinn-Phong shading.
 */
#version 330 core

layout (location = 0) in vec3 inPosition;
layout (location = 1) in vec3 inColor;
layout (location = 2) in vec3 inNormal;

uniform mat4 modelMatrix;
uniform mat4 viewMatrix;
uniform mat4 projectionMatrix;

out vec3 worldPosition;
out vec3 worldNormal;
out vec3 vertexColor;

void main(void)
{
    vec4 worldPos4 = modelMatrix * vec4(inPosition, 1.0);
    worldPosition = worldPos4.xyz / worldPos4.w;

    mat3 normalMatrix = transpose(inverse(mat3(modelMatrix)));
    worldNormal = normalize(normalMatrix * inNormal);

    vertexColor = inColor;

    gl_Position = projectionMatrix * viewMatrix * worldPos4;
}
