/**
 * @file texture.frag
 * @author Student (login: ZHA0067)
 * @brief Outputs the texture color at the interpolated UV coordinates.
 */
#version 330 core

in vec3 worldPosition;
in vec3 worldNormal;
in vec2 uv;

uniform sampler2D textureUnitID;

out vec4 fragColor;

void main(void)
{
    fragColor = texture(textureUnitID, uv);
}