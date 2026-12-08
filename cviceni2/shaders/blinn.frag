/**
 * @file blinn.frag
 * @author Student (login: ZHA0067)
 * @brief Computes Blinn-Phong lighting.
 */
#version 330 core

in vec3 worldPosition;
in vec3 worldNormal;

uniform vec3 lightPosition;
uniform vec3 cameraPosition;

out vec4 out_Color;

void main(void)
{
    const vec3 ambient = vec3(0.1);
    const vec3 objectColor = vec3(0.385, 0.647, 0.812);
    const float shininess = 32.0;

    vec3 normal = normalize(worldNormal);
    vec3 lightDir = normalize(lightPosition - worldPosition);
    float diffuseFactor = max(dot(normal, lightDir), 0.0);
    vec3 diffuse = diffuseFactor * objectColor;

    vec3 specular = vec3(0.0);
    if (diffuseFactor > 0.0) {
        vec3 viewDir = normalize(cameraPosition - worldPosition);
        vec3 halfwayDir = normalize(lightDir + viewDir);
        float specularFactor = pow(max(dot(normal, halfwayDir), 0.0), shininess);
        specular = vec3(specularFactor);
    }

    out_Color = vec4(ambient + diffuse + specular, 1.0);
}
