#ifndef HALFEDGE_H
#define HALFEDGE_H

#include<glm/glm.hpp>
#include<vector>
#include<map>

struct Vertex;
struct Edge;
struct Face;
struct Halfedge;

struct Halfedge {
	Halfedge* twin= nullptr;
	Halfedge* next= nullptr;
	Vertex* vertex= nullptr;
	Edge* edge= nullptr; // 내가 속한 선이 어딘지
	Face* face= nullptr; //내가 속한 면이 어딘지
};

struct Vertex {
	glm::vec3 pt;
	Halfedge* halfedge = nullptr;
};

struct Edge {
	Halfedge* halfedge = nullptr;// 나를 구성하는 화살표 중 하나는 이거야.
};

struct Face {
	Halfedge* halfedge = nullptr;// 내 영역을 돌고 있는 화살표 중 하나는 이거야.
};

class Mesh{
	Mesh();

	void build(const std::vector<glm::vec3>& positions, const std::vector<std::vector<int>>& faceIndices);
	void highlightBoundary(std::vector<glm::vec3>& normals);
};

#endif // !HALFEDGE_H
