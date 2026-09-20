#ifndef VIKING 
#define VIKING 
#include "GL/gl3w.h" 
#include <glm/mat4x4.hpp> 
#include <vector>

class MeshViking {

public:
	MeshViking();
	void setup();
	void draw();
	GLuint vaoHandle;
	GLuint vbo_viking_vertices;
	GLuint ibo_viking_elements;
	GLuint vbo_viking_normals;
	GLuint vbo_viking_texcoords;
	std::vector<glm::vec3> positions;
	std::vector<glm::vec3> normals;
	std::vector<glm::vec2> texcoords;

};
#endif
