/**
 * @file color_uniform.frag
 * @author Student (login: ZHA0067)
 * @brief Outputs the uniform object color.
 */
#version 330 core

uniform vec3 uColor;
out vec4 fragColor;

void main()
{
    fragColor = vec4(uColor, 1.0);
}