#include "Sphere.h"

#include <glm//gtc/constants.hpp>
#include <glm/vec3.hpp>
#include <glm/mat3x3.hpp>
#include <glm/gtc/type_ptr.hpp>

#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/matrix_inverse.hpp>
Sphere::Sphere()
{
}


Sphere::~Sphere()
{
}



Sphere::Sphere(float rad, GLuint sl, GLuint st) :
radius(rad), slices(sl), stacks(st)
{

	nVerts = (slices + 1) * (stacks + 1);
	elements = (slices * 2 * (stacks - 1)) * 3;
	setup();

}

void Sphere::draw() 
{
	glBindVertexArray(VAO); //binding 
	int size;
	glGetBufferParameteriv(GL_ELEMENT_ARRAY_BUFFER, GL_BUFFER_SIZE, &size);
	float elements_count = size / sizeof(unsigned int);
	glDrawElements(GL_TRIANGLES,
		elements_count, //index 수
		GL_UNSIGNED_INT, //indextype
		0 //offset
	); //인덱스가 있을때 
	glBindVertexArray(0); //unbinding
}

void Sphere::generateVerts(float * verts, float * norms, float * tex,
	unsigned int * el)
{
	// Generate positions and normals
	GLfloat theta, phi;
	GLfloat thetaFac = glm::two_pi<float>() / slices;
	GLfloat phiFac = glm::pi<float>() / stacks;
	GLfloat nx, ny, nz, s, t;
	GLuint idx = 0, tIdx = 0;
	for (GLuint i = 0; i <= slices; i++) {
		theta = i * thetaFac;
		s = (GLfloat)i / slices;
		for (GLuint j = 0; j <= stacks; j++) {
			phi = j * phiFac;
			t = (GLfloat)j / stacks;
			nx = sinf(phi) * cosf(theta);
			ny = sinf(phi) * sinf(theta);
			nz = cosf(phi);
			verts[idx] = radius * nx; verts[idx + 1] = radius * ny; verts[idx + 2] = radius * nz;
			norms[idx] = nx; norms[idx + 1] = ny; norms[idx + 2] = nz;
			idx += 3;

			tex[tIdx] = s;
			tex[tIdx + 1] = t;
			tIdx += 2;
		}
	}

	// Generate the element list
	idx = 0;
	for (GLuint i = 0; i < slices; i++) {
		GLuint stackStart = i * (stacks + 1);
		GLuint nextStackStart = (i + 1) * (stacks + 1);
		for (GLuint j = 0; j < stacks; j++) {
			if (j == 0) {
				el[idx] = stackStart;
				el[idx + 1] = stackStart + 1;
				el[idx + 2] = nextStackStart + 1;
				idx += 3;
			}
			else if (j == stacks - 1) {
				el[idx] = stackStart + j;
				el[idx + 1] = stackStart + j + 1;
				el[idx + 2] = nextStackStart + j;
				idx += 3;
			}
			else {
				el[idx] = stackStart + j;
				el[idx + 1] = stackStart + j + 1;
				el[idx + 2] = nextStackStart + j + 1;
				el[idx + 3] = nextStackStart + j;
				el[idx + 4] = stackStart + j;
				el[idx + 5] = nextStackStart + j + 1;
				idx += 6;
			}
		}
	}
}

int Sphere::getVertexArrayHandle() 
{
	return this->VAO;
}

void Sphere::setup() {
	// Verts
	float* v = new float[3 * nVerts]; //vec3
	// Normals
	float* n = new float[3 * nVerts]; //vec3
	// Tex coords
	float* tex = new float[2 * nVerts];  //vec2 : texture coordinate (아직은 안씀)
	// Index
	unsigned int* el = new unsigned int[elements];  //index : type주의 (unsigned int)
	// Generate the vertex data
	generateVerts(v, n, tex, el);  //This function calculate all vertex position and normal

	//dsa 
	glCreateVertexArrays(1, &VAO);

	glCreateBuffers(1, &VBO_position);
	glCreateBuffers(1, &VBO_normal);
	glCreateBuffers(1, &IBO); //ibo(ebo) for indices

	glNamedBufferData(VBO_position, sizeof(float)*3*nVerts, v, GL_STATIC_DRAW);
	glVertexArrayVertexBuffer(
		VAO,
		0,
		VBO_position,
		0,
		sizeof(float) * 3
	);
	glVertexArrayAttribFormat(VAO, 0, 3, GL_FLOAT, GL_FALSE, 0);
	glVertexArrayAttribBinding(VAO, 0, 0);
	glEnableVertexArrayAttrib(VAO, 0);


	glNamedBufferData(VBO_normal, sizeof(float) * 3 * nVerts, n, GL_STATIC_DRAW);
	glVertexArrayVertexBuffer(
		VAO,
		1,
		VBO_normal,
		0,
		sizeof(float) * 3
	);
	glVertexArrayAttribFormat(VAO, 1, 3, GL_FLOAT, GL_FALSE, 0);
	glVertexArrayAttribBinding(VAO, 1, 1);
	glEnableVertexArrayAttrib(VAO, 1);
	//index
	glNamedBufferData(IBO, sizeof(unsigned int)  * elements, el, GL_STATIC_DRAW);
	glVertexArrayElementBuffer(VAO, IBO);

	delete[] v;
	delete[] n;
	delete[] el;
	delete[] tex;
}

