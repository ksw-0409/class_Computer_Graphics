#version 430 core
in vec3 ReflectDir;
in vec3 RefractDirR;
in vec3 RefractDirG;
in vec3 RefractDirB;

out vec4 FragColor;

uniform bool DrawSkyBox; 
uniform samplerCube CubeMapTex;
uniform float ReflectFactor;  // 오브젝트 색상과 큐브맵의 혼합 비율

void main() {
    // 큐브맵에서 반사 방향의 색상을 읽어옴
    vec4 reflectColor = texture(CubeMapTex, ReflectDir);
    vec4 refractColor;
    refractColor.r= texture(CubeMapTex, RefractDirR).r;
    refractColor.g= texture(CubeMapTex, RefractDirG).g;
    refractColor.b= texture(CubeMapTex, RefractDirB).b;

    if (DrawSkyBox) {
        // 스카이박스일 때는 배경 화면 그대로 출력
        FragColor = reflectColor; 
    } else {
        
        FragColor = mix(refractColor, reflectColor, ReflectFactor); 
    }
}