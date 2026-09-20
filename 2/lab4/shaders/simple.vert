#version 450 

//call per vertex
//running on GPU 

layout(location=0)in vec3 pos; //atrribut num 0
layout(location=1)in vec3 normal; //atrribut num 1 

//data to frag shader
out vec3 c;

uniform mat4 mvp;

void main()
{
    c=normal+vec3(1,1,1)/2.0f;

    gl_Position =mvp*vec4(pos,1.0f);
}
