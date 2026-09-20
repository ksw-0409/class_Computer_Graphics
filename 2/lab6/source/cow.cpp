#include"cow.h"

MeshCow::MeshCow() {
	calculateNormal();
	setup();
}

void MeshCow::setup() {
	//dsa 
	glCreateVertexArrays(1, &vaoHandle);
	glCreateBuffers(1, &vbo_cow_vertices);
	glCreateBuffers(1, &ibo_cow_elements); 
	glCreateBuffers(1, &vbo_cow_normals);
	//vertices
	glNamedBufferData(vbo_cow_vertices, sizeof(vertices), vertices, GL_STATIC_DRAW);
	glVertexArrayVertexBuffer(
		vaoHandle,
		0,
		vbo_cow_vertices,
		0,
		sizeof(GLfloat) * 3
	);
	glVertexArrayAttribFormat(vaoHandle, 0, 3, GL_FLOAT, GL_FALSE, 0);
	glVertexArrayAttribBinding(vaoHandle, 0, 0);
	glEnableVertexArrayAttrib(vaoHandle, 0);
	//color
	glNamedBufferData(vbo_cow_normals, normals.size() * sizeof(glm::vec3), normals.data(), GL_STATIC_DRAW);
	glVertexArrayVertexBuffer(
		vaoHandle,
		1,
		vbo_cow_normals,
		0,
		sizeof(GLfloat) * 3
	);
	glVertexArrayAttribFormat(vaoHandle, 1, 3, GL_FLOAT, GL_FALSE, 0);
	glVertexArrayAttribBinding(vaoHandle, 1, 1);
	glEnableVertexArrayAttrib(vaoHandle, 1);
	
	//index
	glNamedBufferData(ibo_cow_elements, sizeof(nvertices), nvertices, GL_STATIC_DRAW);
	glVertexArrayElementBuffer(vaoHandle, ibo_cow_elements);

}

void MeshCow::draw() {
	glBindVertexArray(vaoHandle); //binding 
	int size;
	glGetBufferParameteriv(GL_ELEMENT_ARRAY_BUFFER, GL_BUFFER_SIZE, &size);
	float elements_count = size / sizeof(GLuint);
	glDrawElements(GL_TRIANGLES,
		elements_count, //index 수
		GL_UNSIGNED_INT, //indextype
		0 //offset
	); //인덱스가 있을때 
	glBindVertexArray(0); //unbinding
}

void MeshCow::calculateNormal()
{
	//이 모델이 가진 총 면(삼각형)의 수
	const uint32_t ntris = 3156;
	normals.resize(1732);  
	for (uint32_t i = 0; i < ntris; ++i) {
		uint32_t idx0 = nvertices[i * 3];
		uint32_t idx1 = nvertices[i * 3 + 1];
		uint32_t idx2 = nvertices[i * 3 + 2];
		const glm::vec3& v0 = vertices[idx0];  //v0
		const glm::vec3& v1 = vertices[idx1];  //v1
		const glm::vec3& v2 = vertices[idx2];  //v2
		glm::vec3 n = glm::cross((v1 - v0), (v2 - v0));
		normals[idx0] += n;
		normals[idx1] += n;
		normals[idx2] += n;
	}
	for (auto& n : normals) {
		n = glm::normalize(n);
	}
}