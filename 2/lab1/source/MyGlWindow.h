//#define  FREEGLUT_LIB_PRAGMAS  0

#include <iostream>
#include <GL/gl3w.h>
#include <string>
#include "Loader.h"


class MyGlWindow {
public:
	MyGlWindow(int w, int h);
	void draw();
private:

	
	std::unique_ptr<ShaderProgram> shaderProgram;

	int m_width;
	int m_height;
	GLuint vaoHandler;
	GLuint vbo_position;
	GLuint vbo_color;

	GLuint vbo_vertex;
	void setupBuffer();

};
