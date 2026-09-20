#include"bunny.h"

Bunny::Bunny() {
	//calculateNormal();
	setup();
}

void Bunny::setup() {
	//dsa 
	glCreateVertexArrays(1, &vaoHandle);
	glCreateBuffers(1, &vbo_bunny_all);
	glCreateBuffers(1, &ibo_bunny_elements);
	glNamedBufferData(vbo_bunny_all, sizeof(ModelVertex) * 3161, modelVertices, GL_STATIC_DRAW);
	glVertexArrayVertexBuffer(
		vaoHandle,
		0,
		vbo_bunny_all,
		0,
		sizeof(ModelVertex)
	);
	// Position설정 
	glVertexArrayAttribFormat(vaoHandle, 0, 3, GL_FLOAT, GL_FALSE, 0); 
	glVertexArrayAttribBinding(vaoHandle, 0, 0);
	glEnableVertexArrayAttrib(vaoHandle, 0);

	// Normal설정 
	glVertexArrayAttribFormat(vaoHandle, 1, 3, GL_FLOAT, GL_FALSE, sizeof(ModelVertex::position)); 
	glVertexArrayAttribBinding(vaoHandle, 1, 0);
	glEnableVertexArrayAttrib(vaoHandle, 1);
	//index
	glNamedBufferData(ibo_bunny_elements, sizeof(modelIndices), modelIndices, GL_STATIC_DRAW);
	glVertexArrayElementBuffer(vaoHandle, ibo_bunny_elements);

}

void Bunny::draw() {
	glBindVertexArray(vaoHandle); //binding 
		int size;
		glGetBufferParameteriv(GL_ELEMENT_ARRAY_BUFFER, GL_BUFFER_SIZE, &size);
		float elements_count = size / sizeof(unsigned);
		glDrawElements(GL_TRIANGLES,
			elements_count, //index 수
			GL_UNSIGNED_INT, //indextype
			0 //offset
		); //인덱스가 있을때 
	glBindVertexArray(0); //unbinding
}