#version 450 

//call per vertex
//running on GPU 

layout(location=0)in vec3 pos; //atrribut num 0
layout(location=1)in vec3 color; //atrribut num 1 

//data to frag shader
out vec3 c;

uniform mat4 mvp;

void main()
{
    c=color;

    gl_Position =mvp*vec4(pos,1.0f);
}
