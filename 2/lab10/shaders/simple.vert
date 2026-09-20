#version 450 

//call per vertex
//running on GPU 

layout(location=0)in vec3 pos; //atrribut num 0
layout(location=1)in vec3 normal; //atrribut num 1 

// 프래그먼트 셰이더로 보낼 데이터
out vec3 v_position; 
out vec3 v_normal;

uniform mat4 ModelViewMatrix; //view*model 행렬
uniform mat3 normalMatrix; //노말 행렬
uniform mat4 mvp; //mvp

void main()
{   // 1. 노말을 카메라 좌표계로 변환
    v_normal = normalize(normalMatrix * normal);
    
    // 2. 정점 위치를 카메라 좌표계로 변환 (슬라이드 7의 P' 계산용)
    v_position = vec3(ModelViewMatrix * vec4(pos, 1.0));
    
    // 3. 최종 클립 공간 좌표
    gl_Position = mvp * vec4(pos, 1.0);
}
