#ifndef __PLANE
#define __PLANE

#include "GL/gl3w.h"
#include <glm/mat4x4.hpp>

#include <vector>
#include "Loader.h"

class Plane
{
public:
	Plane();
	void setup(float size, int nSquares);
	void draw();


	GLuint vaoHandle;
	GLuint vbo_plane_vertices, vbo_plane_normals;

	std::vector <glm::vec3> vlists;
	std::vector <glm::vec3> clists;

	float floorColor1[3] = { 0.0f, 0.0f, 0.0f };
	float floorColor2[3] = { 1.0f, 1.0f, 1.0f };

	glm::vec3 p_normal = glm::vec3(0, 1, 0);
	
};

#endif