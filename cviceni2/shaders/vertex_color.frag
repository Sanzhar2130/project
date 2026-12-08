/**
 * @file vertex_color.frag
 * @author Student (login: ZHA0067)
 * @brief Outputs the interpolated vertex color.
 */
#version 330 core

in vec3 fragColor;
out vec4 outColor;

void main()
{
    outColor = vec4(fragColor, 1.0);
}