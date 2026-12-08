/**
 * @file multi_light.vert
 * @author Student (login: ZHA0067)
 * @brief Transforms regular and instanced geometry for scene lighting.
 */
#version 330 core

layout (location = 0) in vec3 localPos;
layout (location = 1) in vec3 localNormal;
layout (location = 2) in vec2 localTexCoord;
layout (location = 3) in mat4 instanceMatrix;
layout (location = 7) in vec3 instanceColor;

uniform mat4 modelMatrix;
uniform mat4 viewMatrix;
uniform mat4 projectionMatrix;
uniform vec3 uColor;
uniform int useInstancing;

out vec3 localPosition;
out vec3 worldPosition;
out vec3 worldNormal;
out vec2 texCoord;
flat out int vVertexID;
flat out vec3 objectColor;

void main(void)
{
    mat4 matrix = (useInstancing == 1) ? instanceMatrix : modelMatrix;
    vec4 worldPos4 = matrix * vec4(localPos, 1.0);
    worldPosition = worldPos4.xyz / worldPos4.w;
    localPosition = localPos;
    vVertexID = gl_VertexID;
    objectColor = (useInstancing == 1) ? instanceColor : uColor;

    mat3 normalMatrix = transpose(inverse(mat3(matrix)));
    worldNormal = normalMatrix * localNormal;
    texCoord = localTexCoord;

    gl_Position = projectionMatrix * viewMatrix * worldPos4;
}
