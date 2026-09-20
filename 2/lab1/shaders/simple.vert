#version 450 

//call per vertex
//running on GPU 

layout(location=0)in vec3 pos; //atrribut num 0
layout(location=1)in vec3 color; //atrribut num 1 

//data to frag shader
out vec3 c;

uniform mat4 Model; //4x4 matrix from app

void main()
{
    c=color;

    //clip coordinate : must set gl_Position
    gl_Position =Model*vec4(pos,1.0f);
}
