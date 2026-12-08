/**
 * @file lambert.frag
 * @author Student (login: ZHA0067)
 * @brief Computes Lambert diffuse lighting.
 */
#version 330 core

in vec3 worldPosition;
in vec3 worldNormal;

uniform vec3 lightPosition;

out vec4 out_Color;

void main(void)
{
    const vec3 ambient = vec3(0.1);
    const vec3 objectColor = vec3(0.385, 0.647, 0.812);

    vec3 normal = normalize(worldNormal);
    vec3 lightDir = normalize(lightPosition - worldPosition);
    float diffuseFactor = max(dot(normal, lightDir), 0.0);
    vec3 diffuse = diffuseFactor * objectColor;

    out_Color = vec4(ambient + diffuse, 1.0);
}
