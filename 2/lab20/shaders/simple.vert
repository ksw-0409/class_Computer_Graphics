#version 430 core
layout(location = 0) in vec3 VertexPosition;
layout(location = 1) in vec3 VertexNormal; 

out vec3 ReflectDir;
out vec3 RefractDirR;
out vec3 RefractDirG;
out vec3 RefractDirB;

uniform bool DrawSkyBox;
uniform mat4 MVP;
uniform mat4 ModelMatrix;        // 로컬 -> 월드 변환 행렬
uniform mat4 NormalMatrix;       // 법선 변환용 행렬
uniform vec3 WorldCameraPosition;// 월드 기준 카메라 위치

uniform float EtaR;
uniform float EtaG;
uniform float EtaB;

void main() {
    if (DrawSkyBox) {
        // 스카이박스는 정점 위치가 곧 샘플링 방향 벡터
        ReflectDir = VertexPosition; 
    } else {
        // 1. 정점의 월드 위치 계산
        vec3 worldPos = vec3(ModelMatrix * vec4(VertexPosition, 1.0));        
        // 2. 제공된 NormalMatrix를 사용하여 법선 벡터를 월드 공간으로 변환
        vec3 worldNormal = normalize(mat3(NormalMatrix) * VertexNormal);        
        // 3. 카메라에서 정점을 바라보는 시선 벡터 (입사 벡터)
        vec3 ViewDir = normalize(worldPos - WorldCameraPosition); 
        
        // 4. 월드 공간 기준 반사 벡터 계산
        ReflectDir = reflect(ViewDir, worldNormal); 

        // 5. 월드 공간 기준 굴절 벡터 계산 
        RefractDirR = refract(ViewDir, worldNormal, EtaR);
        RefractDirG = refract(ViewDir, worldNormal, EtaG);
        RefractDirB = refract(ViewDir, worldNormal, EtaB);
    }
    
    gl_Position = MVP * vec4(VertexPosition, 1.0);
}