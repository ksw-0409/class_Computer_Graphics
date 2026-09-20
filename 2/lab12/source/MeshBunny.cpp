#include "MeshBunny.h"
#include "bunny2.h"
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/matrix_inverse.hpp>
#include <glm/gtc/type_ptr.hpp>

MeshBunny::MeshBunny()
{
	positions.resize(3161);
	normals.resize(3161);
	texcoords.resize(3161);

	for (int i = 0; i < 3161; i++)
	{
		positions[i] = modelVertices[i].position;
		normals[i] = modelVertices[i].normal;
	}

	for (int i = 0; i < 3161; i++)
	{
		positions[i] = modelVertices[i].position;
		normals[i] = modelVertices[i].normal;
		texcoords[i] = modelVertices[i].uv;
	}

	setup();
}

void MeshBunny::setup()
{

	//GLuint vbo_cow_vertices;
	//GLuint ibo_cow_elements;
	//GLuint vbo_cow_normals;
	//DSA (Non - interleaved)
	glCreateVertexArrays(1, &vaoHandle); //Create가 나오면 DSA Gen이 나오면 Non DSA
	glCreateBuffers(1, &vbo_bunny_vertices);
	glCreateBuffers(1, &ibo_bunny_elements);
	glCreateBuffers(1, &vbo_bunny_normals);
	glCreateBuffers(1, &vbo_bunny_texcoords);

	//position
	glNamedBufferData(
		vbo_bunny_vertices,
		sizeof(glm::vec3) * 3161,
		positions.data(),
		GL_STATIC_DRAW
	);

	glVertexArrayVertexBuffer(
		vaoHandle,
		0,
		vbo_bunny_vertices,
		0,
		sizeof(float) * 3
	);

	glVertexArrayAttribFormat(
		vaoHandle,
		0,
		3,
		GL_FLOAT,
		GL_FALSE,
		0
	);

	glVertexArrayAttribBinding(vaoHandle, 0, 0);

	glEnableVertexArrayAttrib(vaoHandle, 0);

	//normal
	glNamedBufferData(
		vbo_bunny_normals,
		sizeof(glm::vec3) * 3161,
		normals.data(),
		GL_STATIC_DRAW
	);

	glVertexArrayVertexBuffer(
		vaoHandle,
		1,
		vbo_bunny_normals,
		0,
		sizeof(float) * 3
	);

	glVertexArrayAttribFormat(
		vaoHandle,
		1,
		3,
		GL_FLOAT,
		GL_FALSE,
		0
	);

	glVertexArrayAttribBinding(vaoHandle, 1, 1);

	glEnableVertexArrayAttrib(vaoHandle, 1);

	// 텍스처 좌표 속성 설정 
	glNamedBufferData(
		vbo_bunny_texcoords,
		sizeof(glm::vec2) * 3161,
		texcoords.data(),
		GL_STATIC_DRAW
	);

	glVertexArrayVertexBuffer(
		vaoHandle,
		2,
		vbo_bunny_texcoords,
		0,
		sizeof(float) * 2
	);

	glVertexArrayAttribFormat(
		vaoHandle,
		2,              // location
		2,              // vec2 (u, v)
		GL_FLOAT,
		GL_FALSE,
		0               // offset
	);

	glVertexArrayAttribBinding(
		vaoHandle,
		2,              // attrib index
		2               // binding index
	);

	glEnableVertexArrayAttrib(
		vaoHandle,
		2
	);

	//index
	glNamedBufferData(
		ibo_bunny_elements,
		sizeof(unsigned int) * 17088,
		modelIndices,
		GL_STATIC_DRAW
	);

	glVertexArrayElementBuffer(
		vaoHandle,
		ibo_bunny_elements
	);
}
void MeshBunny::draw()
{
	glBindVertexArray(vaoHandle);
	int size;
	glGetBufferParameteriv(
		GL_ELEMENT_ARRAY_BUFFER,
		GL_BUFFER_SIZE,
		&size
	);
	float elementCount = size / sizeof(uint32_t);

	//glDrawArrays(GL_TRIANGLES, 0, 0); //index가 없을 때
	glDrawElements(
		GL_TRIANGLES,
		elementCount, //index 수
		GL_UNSIGNED_INT, //index type
		0  //offset
	); //index가 있을 때

	glBindVertexArray(0);
}

