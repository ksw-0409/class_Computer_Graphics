#include"MyPlane.h"

MyPlane::MyPlane(){}

void MyPlane::setup(float size, int tiles) {
	std::vector<glm::vec3> positions;
	std::vector<glm::vec3> normals;

	float tileSize = size / (float)tiles;
	float start = -size * 0.5f; // 중심을 0,0으로 맞추기 위해

	for (int i = 0; i < tiles; i++) {
		for (int j = 0; j < tiles; j++) {
			// 각 격자 셀의 네 모서리 좌표 계산
			float x = start + i * tileSize;
			float z = start + j * tileSize;

			positions.push_back(glm::vec3(x, 0, z));
			positions.push_back(glm::vec3(x, 0, z + tileSize));
			positions.push_back(glm::vec3(x + tileSize, 0, z + tileSize));

			positions.push_back(glm::vec3(x, 0, z));
			positions.push_back(glm::vec3(x + tileSize, 0, z + tileSize));
			positions.push_back(glm::vec3(x + tileSize, 0, z));

			// 모든 정점에 대해 동일한 Normal (0, 1, 0) 추가
			for (int k = 0; k < 6; k++) {
				normals.push_back(glm::vec3(0.0f, 1.0f, 0.0f));
			}
		}
	}
	//dsa 
	glCreateVertexArrays(1, &vaoHandle);
	glCreateBuffers(1, &vbo_vertices);
	glCreateBuffers(1, &vbo_colors);

	glNamedBufferData(vbo_vertices, positions.size()*sizeof(glm::vec3), positions.data(), GL_STATIC_DRAW);
	glVertexArrayVertexBuffer(
		vaoHandle,
		0,
		vbo_vertices,
		0,
		sizeof(glm::vec3)
	);
	glVertexArrayAttribFormat(vaoHandle, 0, 3, GL_FLOAT, GL_FALSE, 0);
	glVertexArrayAttribBinding(vaoHandle, 0, 0);
	glEnableVertexArrayAttrib(vaoHandle, 0);


	glNamedBufferData(vbo_colors, normals.size()*sizeof(glm::vec3), normals.data(), GL_STATIC_DRAW);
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


void MyPlane::draw()
{
	glBindVertexArray(vaoHandle); //binding 
		int bufferSize;
		glGetNamedBufferParameteriv(vbo_vertices, GL_BUFFER_SIZE, &bufferSize);	
		int vertexCount = bufferSize / sizeof(glm::vec3);
		glDrawArrays(GL_TRIANGLES, 0, vertexCount);
	glBindVertexArray(0); //unbinding
}
