#include "Meshviking .h"
#include "viking_room.h"
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/matrix_inverse.hpp>
#include <glm/gtc/type_ptr.hpp>

MeshViking::MeshViking()
{
	int vertexCount = 4725;
	positions.resize(vertexCount);
	normals.resize(vertexCount);
	texcoords.resize(vertexCount);

	for (int i = 0; i < vertexCount; i++)
	{
		positions[i] = modelVertices[i].position;
		normals[i] = modelVertices[i].normal;
		texcoords[i] = modelVertices[i].uv;
	}
	setup();
}


void MeshViking::setup()
{
    // DSA 
    glCreateVertexArrays(1, &vaoHandle);
    glCreateBuffers(1, &vbo_viking_vertices);
    glCreateBuffers(1, &ibo_viking_elements);
    glCreateBuffers(1, &vbo_viking_normals);
    glCreateBuffers(1, &vbo_viking_texcoords);

    int vertexCount = 4725;
    int indexCount = 11484;

    // Position (Binding Index 0)
    glNamedBufferData(vbo_viking_vertices, sizeof(glm::vec3) * vertexCount, positions.data(), GL_STATIC_DRAW);
    glVertexArrayVertexBuffer(vaoHandle, 0, vbo_viking_vertices, 0, sizeof(glm::vec3));
    glVertexArrayAttribFormat(vaoHandle, 0, 3, GL_FLOAT, GL_FALSE, 0);
    glVertexArrayAttribBinding(vaoHandle, 0, 0);
    glEnableVertexArrayAttrib(vaoHandle, 0);

    // Normal (Binding Index 1)
    glNamedBufferData(vbo_viking_normals, sizeof(glm::vec3) * vertexCount, normals.data(), GL_STATIC_DRAW);
    glVertexArrayVertexBuffer(vaoHandle, 1, vbo_viking_normals, 0, sizeof(glm::vec3));
    glVertexArrayAttribFormat(vaoHandle, 1, 3, GL_FLOAT, GL_FALSE, 0);
    glVertexArrayAttribBinding(vaoHandle, 1, 1);
    glEnableVertexArrayAttrib(vaoHandle, 1);

    // Texcoords (Binding Index 2)
    glNamedBufferData(vbo_viking_texcoords, sizeof(glm::vec2) * vertexCount, texcoords.data(), GL_STATIC_DRAW);
    glVertexArrayVertexBuffer(vaoHandle, 2, vbo_viking_texcoords, 0, sizeof(glm::vec2));
    glVertexArrayAttribFormat(vaoHandle, 2, 2, GL_FLOAT, GL_FALSE, 0);
    glVertexArrayAttribBinding(vaoHandle, 2, 2);
    glEnableVertexArrayAttrib(vaoHandle, 2);

    // Index Buffer (EBO)
    glNamedBufferData(ibo_viking_elements, sizeof(unsigned int) * indexCount, modelIndices, GL_STATIC_DRAW);
    glVertexArrayElementBuffer(vaoHandle, ibo_viking_elements);
}

void MeshViking::draw()
{
    if (vaoHandle == 0) return;

    glBindVertexArray(vaoHandle);
    // 현재 VAO에 바인딩된 인덱스 버퍼의 크기를 가져옴
    GLint size = 0;
    glGetNamedBufferParameteriv(ibo_viking_elements, GL_BUFFER_SIZE, &size);
    int elementCount = size / sizeof(unsigned int);

    glDrawElements(
        GL_TRIANGLES,
        elementCount,    
        GL_UNSIGNED_INT,
        0
    );

    glBindVertexArray(0);
}