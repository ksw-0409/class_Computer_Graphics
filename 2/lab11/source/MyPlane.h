#ifndef MYPLANE_H
#define MYPLANE_H

#include <glm/glm.hpp>

#include <vector>
#include "Loader.h"

class MyPlane {
	glm::vec3 normal;
public:
	MyPlane();
	void setup(float size, int tiles);
	void draw();

	GLuint vaoHandle;
	GLuint vbo_vertices, vbo_colors;
};

#endif // !MYPLANE_H