#include "Mesh.h"
#include "bs_ears.h"
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/matrix_inverse.hpp>
#include <glm/gtc/type_ptr.hpp>

Mesh::Mesh()
{
	int vertexCount = 19985;
    int indexCount = 119568;

	positions.resize(vertexCount);
	normals.resize(vertexCount);
	texcoords.resize(vertexCount);

	for (int i = 0; i < vertexCount; i++)
	{
		positions[i] = modelVertices[i].position;
		normals[i] = modelVertices[i].normal;
		texcoords[i] = modelVertices[i].uv;
	}
    computeTangentBasis(vertexCount, indexCount);
	setup();
}


void Mesh::setup()
{
    // DSA 
    glCreateVertexArrays(1, &vaoHandle);
    glCreateBuffers(1, &vbo_vertices);
    glCreateBuffers(1, &ibo_elements);
    glCreateBuffers(1, &vbo_normals);
    glCreateBuffers(1, &vbo_texcoords);
    glCreateBuffers(1, &vbo_tangents);    // 추가
    glCreateBuffers(1, &vbo_bitangents);  // 추가

    int vertexCount = 19985;
    int indexCount = 119568;

    // Position (Binding Index 0)
    glNamedBufferData(vbo_vertices, sizeof(glm::vec3) * vertexCount, positions.data(), GL_STATIC_DRAW);
    glVertexArrayVertexBuffer(vaoHandle, 0, vbo_vertices, 0, sizeof(glm::vec3));
    glVertexArrayAttribFormat(vaoHandle, 0, 3, GL_FLOAT, GL_FALSE, 0);
    glVertexArrayAttribBinding(vaoHandle, 0, 0);
    glEnableVertexArrayAttrib(vaoHandle, 0);

    // Normal (Binding Index 1)
    glNamedBufferData(vbo_normals, sizeof(glm::vec3) * vertexCount, normals.data(), GL_STATIC_DRAW);
    glVertexArrayVertexBuffer(vaoHandle, 1, vbo_normals, 0, sizeof(glm::vec3));
    glVertexArrayAttribFormat(vaoHandle, 1, 3, GL_FLOAT, GL_FALSE, 0);
    glVertexArrayAttribBinding(vaoHandle, 1, 1);
    glEnableVertexArrayAttrib(vaoHandle, 1);

    // Texcoords (Binding Index 2)
    glNamedBufferData(vbo_texcoords, sizeof(glm::vec2) * vertexCount, texcoords.data(), GL_STATIC_DRAW);
    glVertexArrayVertexBuffer(vaoHandle, 2, vbo_texcoords, 0, sizeof(glm::vec2));
    glVertexArrayAttribFormat(vaoHandle, 2, 2, GL_FLOAT, GL_FALSE, 0);
    glVertexArrayAttribBinding(vaoHandle, 2, 2);
    glEnableVertexArrayAttrib(vaoHandle, 2);
    // Tangent (Binding Index 3)
    glNamedBufferData(vbo_tangents, sizeof(glm::vec3) * vertexCount, tangents.data(), GL_STATIC_DRAW);
    glVertexArrayVertexBuffer(vaoHandle, 3, vbo_tangents, 0, sizeof(glm::vec3));
    glVertexArrayAttribFormat(vaoHandle, 3, 3, GL_FLOAT, GL_FALSE, 0);
    glVertexArrayAttribBinding(vaoHandle, 3, 3);
    glEnableVertexArrayAttrib(vaoHandle, 3);
    // Bitangent (Binding Index 4) 
    glNamedBufferData(vbo_bitangents, sizeof(glm::vec3) * vertexCount, bitangents.data(), GL_STATIC_DRAW);
    glVertexArrayVertexBuffer(vaoHandle, 4, vbo_bitangents, 0, sizeof(glm::vec3));
    glVertexArrayAttribFormat(vaoHandle, 4, 3, GL_FLOAT, GL_FALSE, 0);
    glVertexArrayAttribBinding(vaoHandle, 4, 4);
    glEnableVertexArrayAttrib(vaoHandle, 4);
    // Index Buffer (EBO)
    glNamedBufferData(ibo_elements, sizeof(unsigned int) * indexCount, modelIndices, GL_STATIC_DRAW);
    glVertexArrayElementBuffer(vaoHandle, ibo_elements);
}

void Mesh::draw()
{
    if (vaoHandle == 0) return;

    glBindVertexArray(vaoHandle);
    // 현재 VAO에 바인딩된 인덱스 버퍼의 크기를 가져옴
    GLint size = 0;
    glGetNamedBufferParameteriv(ibo_elements, GL_BUFFER_SIZE, &size);
    int elementCount = size / sizeof(unsigned int);

    glDrawElements(
        GL_TRIANGLES,
        elementCount,    
        GL_UNSIGNED_INT,
        0
    );

    glBindVertexArray(0);
}

void Mesh::computeTangentBasis(int vertexCount, int indexCount)
{
    // 1. 정점 개수(19985)만큼 미리 공간을 확보하고 0으로 초기화
    tangents.resize(vertexCount, glm::vec3(0.0f));
    bitangents.resize(vertexCount, glm::vec3(0.0f));

    // 2. 인덱스 버퍼를 3개씩 순회 (삼각형 단위)
    for (int i = 0; i < indexCount; i += 3)
    {
        // 슬라이드의 Shortcuts for vertices/UVs를 인덱스 기반으로 변경
        unsigned int idx0 = modelIndices[i];
        unsigned int idx1 = modelIndices[i + 1];
        unsigned int idx2 = modelIndices[i + 2];

        glm::vec3& v0 = positions[idx0];
        glm::vec3& v1 = positions[idx1];
        glm::vec3& v2 = positions[idx2];

        glm::vec2& uv0 = texcoords[idx0];
        glm::vec2& uv1 = texcoords[idx1];
        glm::vec2& uv2 = texcoords[idx2];

        // Edges of the triangle
        glm::vec3 deltaPos1 = v1 - v0;
        glm::vec3 deltaPos2 = v2 - v0;

        // UV delta
        glm::vec2 deltaUV1 = uv1 - uv0;
        glm::vec2 deltaUV2 = uv2 - uv0;

        // 슬라이드의 핵심 공식 (빨간 점선 박스)
        float r = 1.0f / (deltaUV1.x * deltaUV2.y - deltaUV1.y * deltaUV2.x);
        glm::vec3 tangent = (deltaPos1 * deltaUV2.y - deltaPos2 * deltaUV1.y) * r;
        glm::vec3 bitangent = (deltaPos2 * deltaUV1.x - deltaPos1 * deltaUV2.x) * r;

        // [중요] push_back 대신 해당 정점 인덱스에 공유되도록 더해줌 (Save it for all 3 vertices)
        tangents[idx0] += tangent;
        tangents[idx1] += tangent;
        tangents[idx2] += tangent;

        bitangents[idx0] += bitangent;
        bitangents[idx1] += bitangent;
        bitangents[idx2] += bitangent;
    }

    // 3. 더해진 벡터들을 노말과 직교화(Gram-Schmidt) 및 정규화(Normalize) 해줍니다.
    for (int i = 0; i < vertexCount; i++)
    {
        // 정형화된 정규화 작업
        tangents[i] = glm::normalize(tangents[i] - normals[i] * glm::dot(normals[i], tangents[i]));
        bitangents[i] = glm::normalize(bitangents[i]);
    }
}