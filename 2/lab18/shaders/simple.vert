#version 430 core
layout (location = 0) in vec3 VertexPosition;

out vec3 ReflectDir;

uniform mat4 MVP;

void main() {
    ReflectDir = VertexPosition; // 정점 위치를 방향 벡터로 그대로 사용
    gl_Position = MVP * vec4(VertexPosition, 1.0);
}