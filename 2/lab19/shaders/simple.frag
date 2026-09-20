#version 430 core
in vec3 ReflectDir;

out vec4 FragColor;

uniform bool DrawSkyBox; 
uniform samplerCube CubeMapTex;
uniform vec4 MaterialColor;   // 오브젝트 자체 색상 (크롬 재질 등)
uniform float ReflectFactor;  // 오브젝트 색상과 큐브맵의 혼합 비율

void main() {
    // 큐브맵에서 반사 방향의 색상을 읽어옴
    vec4 cubeMapColor = texture(CubeMapTex, ReflectDir);

    if (DrawSkyBox) {
        // 스카이박스일 때는 배경 화면 그대로 출력
        FragColor = cubeMapColor; 
    } else {
        // 버니일 때는 고유 색상(MaterialColor)과 반사광(cubeMapColor)을 설정된 비율로 혼합!
        // vec4(MaterialColor, 1.0)을 통해 vec3를 vec4 포맷으로 맞춰줍니다.
        FragColor = mix(MaterialColor, cubeMapColor, ReflectFactor); 
    }
}