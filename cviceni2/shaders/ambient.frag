/**
 * @file ambient.frag
 * @author Student (login: ZHA0067)
 * @brief Outputs a constant surface color.
 */
#version 330 core

out vec4 out_Color;

void main(void)
{
    const vec3 objectColor = vec3(0.1);
    out_Color = vec4(objectColor, 1.0);
}
