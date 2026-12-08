/**
 * @file multi_light.frag
 * @author Student (login: ZHA0067)
 * @brief Combines directional, point, and spot lights for scene shading.
 */
#version 330 core

#define MAX_LIGHTS 16

struct Light {
    int type; 
    int enabled;

    vec3 position;
    vec3 direction;
    vec3 color;

    float constant;
    float linear;
    float quadratic;

    float cutOff;
    float outerCutOff;
};

in vec3 localPosition;
in vec3 worldPosition;
in vec3 worldNormal;
in vec2 texCoord;
flat in int vVertexID;
flat in vec3 objectColor;

uniform Light lights[MAX_LIGHTS];
uniform int numberOfLights;
uniform int spotFalloffMode;
uniform int isTree;

uniform vec3 cameraPosition;

uniform sampler2D textureUnitID;
uniform int useTexture;

out vec4 out_Color;

vec3 calcLight(Light light, vec3 normal, vec3 viewDir, vec3 baseColor) {
    if (light.enabled == 0) {
        return vec3(0.0);
    }

    vec3 lightDir;
    float attenuation = 1.0;

    if (light.type == 1) {
        lightDir = normalize(-light.direction);
    } else {
        vec3 toLight = light.position - worldPosition;
        float distance = length(toLight);
        lightDir = normalize(toLight);
        attenuation = 1.0 / (light.constant + light.linear * distance + light.quadratic * (distance * distance));
    }

    float intensity = 1.0;
    if (light.type == 2) {
        float theta = dot(lightDir, normalize(-light.direction));
        float epsilon = max(light.cutOff - light.outerCutOff, 0.0001);

        if (spotFalloffMode == 0) {
            intensity = (theta > light.cutOff) ? 1.0 : 0.0;
        } else {
            intensity = clamp((theta - light.outerCutOff) / epsilon, 0.0, 1.0);
        }
    }

    float diff = max(dot(normal, lightDir), 0.0);
    vec3 diffuse = diff * light.color * baseColor;

    vec3 specular = vec3(0.0);
    if (diff > 0.0) {
        vec3 halfVector = normalize(lightDir + viewDir);
        float spec = pow(max(dot(normal, halfVector), 0.0), 32.0);
        specular = spec * light.color * vec3(0.35);
    }

    return attenuation * intensity * (diffuse + specular);
}

void main(void) {
    vec3 normal = normalize(worldNormal);
    vec3 viewDir = normalize(cameraPosition - worldPosition);

    vec3 baseColor = objectColor;
    if (useTexture == 1) {
        baseColor *= texture(textureUnitID, texCoord).rgb;
    } else if (isTree == 1) {
        float hNorm = clamp((localPosition.y - 0.0) / (4.5 - 0.0), 0.0, 1.0);
        if (vVertexID <= 36443) {
            vec3 barkDark  = vec3(0.24, 0.14, 0.07);
            vec3 barkLight = vec3(0.42, 0.26, 0.14);
            baseColor = barkDark + hNorm * (barkLight - barkDark);
        } else {
            vec3 leafDark  = objectColor * 0.65;
            vec3 leafLight = objectColor * 1.15;
            baseColor = leafDark + hNorm * (leafLight - leafDark);
        }
    }

    vec3 result = vec3(0.2) * baseColor;

    int count = min(numberOfLights, MAX_LIGHTS);
    for (int i = 0; i < count; i++) {
        result += calcLight(lights[i], normal, viewDir, baseColor);
    }

    out_Color = vec4(result, 1.0);
}
