#ifndef CHECKEREFLOOR
#define CHECKEREFLOOR


#include <glm/glm.hpp>

#include <vector>
#include "Loader.h"

class CheckerdFloor {
	glm::vec3 color1,color2;
public:
	CheckerdFloor(glm::vec3 color1, glm::vec3 color2);
	void setup(float size, int tiles);
	void draw();

	GLuint vaoHandle;
	GLuint vbo_vertices, vbo_colors;
};

#endif // !CHECKEREFLOOR
