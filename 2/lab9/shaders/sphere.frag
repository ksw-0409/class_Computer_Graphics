#version 450
//call per pixl

in vec3 LightIntensity;

//반드시 fragment shader 는 하나이상의 vec4 타입의 out 이 있어야 함 
out vec4 fragColor;
void main()
{
    //fragment 의 색상 결정 
    fragColor =vec4(LightIntensity,1.0f);
}