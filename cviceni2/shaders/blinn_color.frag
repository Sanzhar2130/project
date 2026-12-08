/**
 * @file blinn_color.frag
 * @author Student (login: ZHA0067)
 * @brief Applies Blinn-Phong shading to interpolated vertex colors.
 */
#version 330 core

in vec3 worldPosition;
in vec3 worldNormal;
in vec3 vertexColor;

uniform vec3 cameraPosition;

out vec4 out_Color;

void main(void)
{
    const vec3 lightPosition = vec3(0.0);
    const float ambientStrength = 0.1;
    const float shininess = 32.0;

    vec3 normal = normalize(worldNormal);
    vec3 lightDir = normalize(lightPosition - worldPosition);
    float diffuseFactor = max(dot(normal, lightDir), 0.0);
    vec3 ambient = ambientStrength * vertexColor;
    vec3 diffuse = diffuseFactor * vertexColor;

    vec3 specular = vec3(0.0);
    if (diffuseFactor > 0.0) {
        vec3 viewDir = normalize(cameraPosition - worldPosition);
        vec3 halfwayDir = normalize(lightDir + viewDir);
        float specularFactor = pow(max(dot(normal, halfwayDir), 0.0), shininess);
        specular = vec3(specularFactor);
    }

    out_Color = vec4(ambient + diffuse + specular, 1.0);
}
