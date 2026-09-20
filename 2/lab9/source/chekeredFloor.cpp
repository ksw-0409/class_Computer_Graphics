#include"checkeredFloor.h"

CheckerdFloor::CheckerdFloor(glm::vec3 color1, glm::vec3 clolr2):color1(color1),color2(clolr2) {}

void CheckerdFloor::setup(float size, int tiles) {
	std::vector<glm::vec4>vertexes;
	std::vector<glm::vec3>colors;

	float max = size *0.5f, min = -size * 0.5f;
	float tileSize = size / ((float)tiles);
	float xpointer = min, ypointer = min;

	for (int x = 0;x < tiles;x++) {
		ypointer = min;
		for (int y = 0;y < tiles;y++) {
			if ((x + y) % 2 == 0) {
				colors.push_back(color1);
				colors.push_back(color1);
				colors.push_back(color1);
				colors.push_back(color1);
				colors.push_back(color1);
				colors.push_back(color1);
			}
			else {
				colors.push_back(color2);
				colors.push_back(color2);
				colors.push_back(color2);
				colors.push_back(color2);
				colors.push_back(color2);
				colors.push_back(color2);
			}
			vertexes.push_back(glm::vec4(xpointer,0,ypointer,1));
			vertexes.push_back(glm::vec4(xpointer, 0, ypointer+tileSize, 1));
			vertexes.push_back(glm::vec4(xpointer+tileSize, 0, ypointer+tileSize, 1));

			vertexes.push_back(glm::vec4(xpointer, 0, ypointer, 1));
			vertexes.push_back(glm::vec4(xpointer+tileSize, 0, ypointer+tileSize, 1));
			vertexes.push_back(glm::vec4(xpointer+tileSize, 0, ypointer, 1));
			ypointer += tileSize;
		}
		xpointer += tileSize;
	}
	//dsa 
	glCreateVertexArrays(1, &vaoHandle);
	glCreateBuffers(1, &vbo_vertices);
	glCreateBuffers(1, &vbo_colors);

	glNamedBufferData(vbo_vertices, vertexes.size()*sizeof(glm::vec4), vertexes.data(), GL_STATIC_DRAW);
	glVertexArrayVertexBuffer(
		vaoHandle,
		0,
		vbo_vertices,
		0,
		sizeof(glm::vec4)
	);
	glVertexArrayAttribFormat(vaoHandle, 0, 3, GL_FLOAT, GL_FALSE, 0);
	glVertexArrayAttribBinding(vaoHandle, 0, 0);
	glEnableVertexArrayAttrib(vaoHandle, 0);


	glNamedBufferData(vbo_colors, colors.size()*sizeof(glm::vec3), colors.data(), GL_STATIC_DRAW);
	glVertexArrayVertexBuffer(
		vaoHandle,
		1,
		vbo_colors,
		0,
		sizeof(glm::vec3)
	);
	glVertexArrayAttribFormat(vaoHandle, 1, 3, GL_FLOAT, GL_FALSE, 0);
	glVertexArrayAttribBinding(vaoHandle, 1, 1);
	glEnableVertexArrayAttrib(vaoHandle, 1);
	glVertexArrayElementBuffer(vaoHandle, 0);
}


void CheckerdFloor::draw()
{
	glBindVertexArray(vaoHandle); //binding 
		int bufferSize;
		glGetNamedBufferParameteriv(vbo_vertices, GL_BUFFER_SIZE, &bufferSize);	
		int vertexCount = bufferSize / sizeof(glm::vec4);
		glDrawArrays(GL_TRIANGLES, 0, vertexCount);
	glBindVertexArray(0); //unbinding
}
