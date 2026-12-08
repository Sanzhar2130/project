/**
 * @file phong.frag
 * @author Student (login: ZHA0067)
 * @brief Computes Phong lighting.
 */
#version 330 core

in vec3 worldPosition;
in vec3 worldNormal;

uniform vec3 lightPosition;
uniform vec3 cameraPosition;

out vec4 fragColor;

void main(void)
{
    vec3 normal = normalize(worldNormal);
    vec3 lightDir = normalize(lightPosition - worldPosition);
    vec3 viewDir = normalize(cameraPosition - worldPosition);

    vec3 ambient = vec3(0.1);

    float diff = max(dot(normal, lightDir), 0.0);
    vec3 objectColor = vec3(0.385, 0.647, 0.812);
    vec3 diffuse = diff * objectColor;

    vec3 specular = vec3(0.0);
    if (diff > 0.0) {
        vec3 reflectDir = reflect(-lightDir, normal);
        float shininess = 32.0;
        float spec = pow(max(dot(reflectDir, viewDir), 0.0), shininess);
        specular = vec3(spec);
    }

    fragColor = vec4(ambient + diffuse + specular, 1.0);
}
