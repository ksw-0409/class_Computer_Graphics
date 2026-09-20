


#include "cube.h"
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/matrix_inverse.hpp>
#include <glm/gtc/type_ptr.hpp>

colorCube::colorCube()
{

	setup();
}

void colorCube::setup()
{
	
	GLfloat cube_vertices[] = {
		// front
		-1.0, -1.0, 1.0,
		1.0, -1.0, 1.0,
		1.0, 1.0, 1.0,
		-1.0, 1.0, 1.0,
		// back
		-1.0, -1.0, -1.0,
		1.0, -1.0, -1.0,
		1.0, 1.0, -1.0,
		-1.0, 1.0, -1.0,
	};

	GLfloat cube_colors[] = {
		// front colors
		1.0, 0.0, 0.0,
		0.0, 1.0, 0.0,
		0.0, 0.0, 1.0,
		1.0, 1.0, 1.0,
		// back colors
		1.0, 0.0, 0.0,
		0.0, 1.0, 0.0,
		0.0, 0.0, 1.0,
		1.0, 1.0, 1.0,
	};

	//인덱스를 사용 
	GLushort cube_elements[] = {
		// front
		0, 1, 2,
		2, 3, 0,
		// top
		1, 5, 6,
		6, 2, 1,
		// back
		7, 6, 5,
		5, 4, 7,
		// bottom
		4, 0, 3,
		3, 7, 4,
		// left
		4, 5, 1,
		1, 0, 4,
		// right
		3, 2, 6,
		6, 7, 3,
	};

	//dsa 
	glCreateVertexArrays(1,&vaoHandle);
	
	glCreateBuffers(1, &vbo_cube_vertices);
	glCreateBuffers(1, &vbo_cube_colors);
	glCreateBuffers(1, &ibo_cube_elements); //ibo(ebo) for indices

	glNamedBufferData(vbo_cube_vertices, sizeof(cube_vertices), cube_vertices, GL_STATIC_DRAW);
	glVertexArrayVertexBuffer(
		vaoHandle,
		0,
		vbo_cube_vertices,
		0,
		sizeof(GLfloat) * 3
	);
	glVertexArrayAttribFormat(vaoHandle,0, 3, GL_FLOAT, GL_FALSE, 0);
	glVertexArrayAttribBinding(vaoHandle, 0, 0);
	glEnableVertexArrayAttrib(vaoHandle, 0);
	
	
	glNamedBufferData(vbo_cube_colors, sizeof(cube_colors), cube_colors, GL_STATIC_DRAW);
	glVertexArrayVertexBuffer(
		vaoHandle,
		1,
		vbo_cube_colors,
		0,
		sizeof(GLfloat) * 3
	);
	glVertexArrayAttribFormat(vaoHandle, 1, 3, GL_FLOAT, GL_FALSE, 0);
	glVertexArrayAttribBinding(vaoHandle, 1, 1);
	glEnableVertexArrayAttrib(vaoHandle,1);
	//index
	glNamedBufferData(ibo_cube_elements, sizeof(cube_elements), cube_elements, GL_STATIC_DRAW);
	glVertexArrayElementBuffer(vaoHandle, ibo_cube_elements);


}

void colorCube::draw()
{
	glBindVertexArray(vaoHandle); //binding 
		int size;
		glGetBufferParameteriv(GL_ELEMENT_ARRAY_BUFFER, GL_BUFFER_SIZE,&size);
		float elements_count = size / sizeof(GLushort);
		glDrawElements(GL_TRIANGLES,
			elements_count, //index 수
			GL_UNSIGNED_SHORT, //indextype
			0 //offset
		); //인덱스가 있을때 
	glBindVertexArray(0); //unbinding
}

/////////////

