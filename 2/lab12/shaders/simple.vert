#version 450 

layout(location = 0) in vec3 coord3d; // 0 : attribu # (pos)
layout(location = 1) in vec3 normal;// 1 : attribu # (color)
layout(location = 2) in vec2 vertexTexCoord;

out vec3 Position;
out vec3 Normal;
out vec2 TexCoord;

uniform mat3 nmat;
uniform mat4 vm;

uniform mat4 mvp; 

void main()
{
    TexCoord = vertexTexCoord;

    Position = vec3(vm * vec4(coord3d,1.0f));

    Normal = nmat * normal;

    gl_Position = mvp * vec4(coord3d, 1.0f);

}
