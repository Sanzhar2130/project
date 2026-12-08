/**
 * @file skybox.frag
 * @author Student (login: ZHA0067)
 * @brief Samples the skybox cubemap.
 */
#version 330 core
out vec4 FragColor;

in vec3 TexCoords;

uniform samplerCube skybox;

void main() {
    FragColor = texture(skybox, TexCoords);
}