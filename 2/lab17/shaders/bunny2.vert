#version 450

layout(location=0) in vec3 pos;
layout(location=1) in vec3 normal;

uniform mat4 mvp;
uniform float outlineThickness = 0.02; // 외곽선 두께 조절용 변수

void main()
{
    // 정점을 자신의 노말(바깥) 방향으로 살짝 확장하여 뚱뚱하게 만듦
    vec3 extrudedPos = pos + (normal * outlineThickness);
    
    // 뚱뚱해진 정점 좌표를 클립 공간으로 변환
    gl_Position = mvp * vec4(extrudedPos, 1.0);
}