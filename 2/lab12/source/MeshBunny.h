#ifndef __BUNNY
#define __BUNNY
#include "GL/gl3w.h" 
#include <glm/mat4x4.hpp> 
#include <vector>


class MeshBunny {

public:
	MeshBunny();
	void setup();
	void draw();
	GLuint vaoHandle;
	GLuint vbo_bunny_vertices;
	GLuint ibo_bunny_elements;
	GLuint vbo_bunny_normals;
	GLuint vbo_bunny_texcoords;
	std::vector<glm::vec3> positions;
	std::vector<glm::vec3> normals;
	std::vector<glm::vec2> texcoords;

};
#endif
