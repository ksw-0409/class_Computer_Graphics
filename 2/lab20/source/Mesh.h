#ifndef MESH 
#define MESH 
#include "GL/gl3w.h" 
#include <glm/mat4x4.hpp> 
#include <vector>

class Mesh{

public:
	Mesh();
	void setup();
	void draw();
	
	GLuint vaoHandle;
	GLuint vbo_vertices;
	GLuint ibo_elements;
	GLuint vbo_normals;
	GLuint vbo_texcoords;
	std::vector<glm::vec3> positions;
	std::vector<glm::vec3> normals;
	std::vector<glm::vec2> texcoords;

	//노말멥 
	std::vector<glm::vec3> tangents;
	std::vector<glm::vec3> bitangents; // 추가
	GLuint vbo_tangents = 0;
	GLuint vbo_bitangents = 0; // 추가
	// 계산 함수 선언
	void computeTangentBasis(int vertexCount, int indexCount);

};
#endif
