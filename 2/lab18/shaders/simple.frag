#version 430 core
in vec3 ReflectDir;

out vec4 FragColor;

uniform bool DrawSkyBox; 
uniform samplerCube CubeMapTex;

void main() {
    if (DrawSkyBox) {
        FragColor = texture(CubeMapTex, ReflectDir); 
    } else {
        FragColor = vec4(0.2f, 0.2f, 0.2f, 1.0f); 
    }
}