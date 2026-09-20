#ifndef SKYBOX_H
#define SKYBOX_H

#include <string>
#include <iostream>
#include <vector>

#include "GL/gl3w.h" 
#include <glm/mat4x4.hpp> 
#include "stb_image.h"

class SkyBox
{
private:
    GLuint vaoHandle;
    GLuint vboHandle; // VBO 핸들
    GLuint eboHandle; // IBO 핸들
public:
    SkyBox();
    ~SkyBox(); // 추가: 소멸자에서 GPU 자원 해제
    void draw();
    GLuint loadCubemap();
    GLuint texID;
};

#endif // !SKYBOX_H
