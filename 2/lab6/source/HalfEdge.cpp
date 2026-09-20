#include"HalfEdge.h"

Mesh::Mesh() {};

void Mesh::build(const std::vector<glm::vec3>& points, const std::vector<std::vector<int>>& faceIndices) {
    // 1. 정점(Vertex) 객체 먼저 생성
    for (int i = 0; i < points.size(); ++i) {
        Vertex* v = new Vertex();
        v->pt = points[i];
        v->id = i;
        vertices.push_back(v);
    }

    // 파이썬의 edges = {} 역할 [cite: 121, 128]
    // key: (min_id, max_id), value: 해당 모서리를 공유하는 Half-edge들의 리스트
    std::map<std::pair<int, int>, std::vector<Halfedge*>> edgeMap;

    // 2. 면(Face)을 순회하며 Half-edge 생성 [cite: 122]
    for (int f_id = 0; f_id < faceIndices.size(); ++f_id) {
        Face* f = new Face();
        faces.push_back(f);

        const auto& v_ids = faceIndices[f_id];
        std::vector<Halfedge*> face_hes;

        for (int i = 0; i < 3; ++i) {
            int v_start = v_ids[i];
            int v_end = v_ids[(i + 1) % 3]; // [cite: 125]

            // Half-edge 생성 및 기본 정보 설정 [cite: 126]
            Halfedge* he = new Halfedge();
            he->vertex = vertices[v_end]; // 이 화살표가 가리키는 정점 [cite: 103]
            he->face = f;                // 이 화살표가 속한 면 [cite: 105]
            halfedges.push_back(he);
            face_hes.push_back(he);

            // 정점에서 나가는 첫 번째 halfedge 설정
            vertices[v_start]->halfedge = he;

            // 파이썬 로직: twin 연결을 위한 key 생성 [cite: 128-131]
            std::pair<int, int> key = { std::min(v_start, v_end), std::max(v_start, v_end) };
            edgeMap[key].push_back(he);
        }

        // CCW 방향으로 next 연결 설정 [cite: 95, 102]
        for (int i = 0; i < 3; ++i) {
            face_hes[i]->next = face_hes[(i + 1) % 3];
        }
        f->halfedge = face_hes[0]; // 면에서 halfedge 하나 참조 [cite: 116]
    }

    // 3. Twin 연결 및 Edge 객체 생성 [cite: 132-136]
    for (auto& entry : edgeMap) {
        const auto& hes = entry.second;

        // 실제 물리적 모서리(Edge) 객체 생성 [cite: 110]
        Edge* e = new Edge();
        edges.push_back(e);

        if (hes.size() == 2) {
            // 파이썬 로직: 짝이 맞으면 서로 twin으로 연결 [cite: 134-136]
            hes[0]->twin = hes[1];
            hes[1]->twin = hes[0];

            hes[0]->edge = e;
            hes[1]->edge = e;
            e->halfedge = hes[0];
        }
        else {
            // Boundary Edge 처리: twin이 없는 경우 [cite: 274-277]
            hes[0]->edge = e;
            e->halfedge = hes[0];
            // hes[0]->twin은 nullptr 상태 유지 (경계선 검출에 사용) 
        }
    }
}

void Mesh::highlightBoundary(std::vector<glm::vec3>& normals) {
    for (auto he : halfedges) {
        // 짝꿍(twin)이 없다는 건 밖이 뚫려 있다는 뜻! [cite: 321]
        if (he->twin == nullptr) {
            // 16p 로직 그대로 적용 [cite: 322-326]
            int v_start = he->vertex->id;
            int v_end = he->next->vertex->id;

            // 경계선에 있는 정점들의 노멀을 0으로 만들어 검게 표시
            normals[v_start] = glm::vec3(0.0f, 0.0f, 0.0f);
            normals[v_end] = glm::vec3(0.0f, 0.0f, 0.0f);
        }
    }
}