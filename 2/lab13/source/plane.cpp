#include "Plane.h"
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/matrix_inverse.hpp>
#include <glm/gtc/type_ptr.hpp>


Plane::Plane()
{
	setup(30.0f, 30);
}

void Plane::setup(float size, int nSquares)
{
	// parameters:
	float maxX = size / 2, maxY = size / 2;
	float minX = -size / 2, minY = -size / 2;

	int x, y;
	//int v[3];
	int i;
	float xp, yp, xd, yd;
	//v[2] = 0;
	xd = (maxX - minX) / ((float)nSquares);
	yd = (maxY - minY) / ((float)nSquares);

	for (x = 0, xp = minX; x < nSquares; x++, xp += xd) {
		for (y = 0, yp = minY, i = x; y < nSquares; y++, i++, yp += yd) {
			if (i % 2 == 1) {
				clists.push_back(glm::vec3(floorColor1[0], floorColor1[1], floorColor1[2]));
				clists.push_back(glm::vec3(floorColor1[0], floorColor1[1], floorColor1[2]));
				clists.push_back(glm::vec3(floorColor1[0], floorColor1[1], floorColor1[2]));
				clists.push_back(glm::vec3(floorColor1[0], floorColor1[1], floorColor1[2]));
				clists.push_back(glm::vec3(floorColor1[0], floorColor1[1], floorColor1[2]));
				clists.push_back(glm::vec3(floorColor1[0], floorColor1[1], floorColor1[2]));
			}
			else {
				clists.push_back(glm::vec3(floorColor2[0], floorColor2[1], floorColor2[2]));
				clists.push_back(glm::vec3(floorColor2[0], floorColor2[1], floorColor2[2]));
				clists.push_back(glm::vec3(floorColor2[0], floorColor2[1], floorColor2[2]));
				clists.push_back(glm::vec3(floorColor2[0], floorColor2[1], floorColor2[2]));
				clists.push_back(glm::vec3(floorColor2[0], floorColor2[1], floorColor2[2]));
				clists.push_back(glm::vec3(floorColor2[0], floorColor2[1], floorColor2[2]));

			}
			vlists.push_back(glm::vec3(xp, 0, yp));
			vlists.push_back(glm::vec3(xp, 0, yp + yd));
			vlists.push_back(glm::vec3(xp + xd, 0, yp + yd));

			vlists.push_back(glm::vec3(xp, 0, yp));
			vlists.push_back(glm::vec3(xp + xd, 0, yp + yd));
			vlists.push_back(glm::vec3(xp + xd, 0, yp));



		} // end of for j
	}// end of for 

	//DSA (Non - interleaved)
	glCreateVertexArrays(1, &vaoHandle); //Create가 나오면 DSA Gen이 나오면 Non DSA
	glCreateBuffers(1, &vbo_plane_vertices);  //vbo for position
	glCreateBuffers(1, &vbo_plane_normals);   //vbo for color
	

	//position
	glNamedBufferData(
		vbo_plane_vertices,
		sizeof(glm::vec3) * vlists.size(),
		vlists.data(),
		GL_STATIC_DRAW
	);

	glVertexArrayVertexBuffer(
		vaoHandle,
		0,
		vbo_plane_vertices,
		0,
		sizeof(glm::vec3)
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


	std::vector<glm::vec3> normals(vlists.size(), glm::vec3(0.0f, 1.0f, 0.0f));

	glNamedBufferData(
		vbo_plane_normals,
		sizeof(glm::vec3) * normals.size(),
		normals.data(),
		GL_STATIC_DRAW
	);

	glVertexArrayVertexBuffer(
		vaoHandle,
		1,
		vbo_plane_normals,
		0,
		sizeof(glm::vec3)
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

}

void Plane::draw()
{
	glBindVertexArray(vaoHandle);
	//int size;
	//glGetBufferParameteriv(
	//	GL_ELEMENT_ARRAY_BUFFER,
	//	GL_BUFFER_SIZE,
	//	&size
	//);
	//float elementCount = size / sizeof(GLushort);

	glDrawArrays(GL_TRIANGLES, 0, vlists.size()); //index가 없을 때


	glBindVertexArray(0);


}

/////////////

