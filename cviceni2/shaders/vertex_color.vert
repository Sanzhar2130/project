/**
 * @file vertex_color.vert
 * @author Student (login: ZHA0067)
 * @brief Transforms vertices and passes their colors to the fragment shader.
 */
#version 330 core

layout (location = 0) in vec3 inPosition;
layout (location = 1) in vec3 inColor;
layout (location = 2) in vec3 inNormal;

uniform mat4 modelMatrix;
uniform mat4 viewMatrix;
uniform mat4 projectMatrix;

out vec3 fragColor;

void main()
{
    gl_Position = projectMatrix * viewMatrix * modelMatrix * vec4(inPosition, 1.0);
    fragColor = inColor;
}