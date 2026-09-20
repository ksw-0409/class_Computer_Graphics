#include"Skybox.h"

SkyBox::SkyBox() {
    // 정의된 정점 데이터 및 인덱스 데이터 정의
    float side = 50.0f;
    float side2 = side / 2.0f;

    float v[24 * 3] = {
        // Front
        -side2, -side2,  side2,   side2, -side2,  side2,   side2,  side2,  side2,  -side2,  side2,  side2,
        // Right
         side2, -side2,  side2,   side2, -side2, -side2,   side2,  side2, -side2,   side2,  side2,  side2,
         // Back
         -side2, -side2, -side2,  -side2,  side2, -side2,   side2,  side2, -side2,   side2, -side2, -side2,
         // Left
         -side2, -side2,  side2,  -side2,  side2,  side2,  -side2,  side2, -side2,  -side2, -side2, -side2,
         // Bottom
         -side2, -side2,  side2,  -side2, -side2, -side2,   side2, -side2, -side2,   side2, -side2,  side2,
         // Top
         -side2,  side2,  side2,   side2,  side2,  side2,   side2,  side2, -side2,  -side2,  side2, -side2
    };

    GLuint el[] = {
        0,2,1,    0,3,2,    4,6,5,    4,7,6,
        8,10,9,   8,11,10,  12,14,13, 12,15,14,
        16,18,17, 16,19,18, 20,22,21, 20,23,22
    };

    // 멤버 변수에 바로 할당합니다.
    glGenVertexArrays(1, &vaoHandle);
    glGenBuffers(1, &vboHandle);
    glGenBuffers(1, &eboHandle);

    glBindVertexArray(vaoHandle);

    glBindBuffer(GL_ARRAY_BUFFER, vboHandle);
    glBufferData(GL_ARRAY_BUFFER, sizeof(v), v, GL_STATIC_DRAW);

    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, eboHandle);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(el), el, GL_STATIC_DRAW);

    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);

    glBindVertexArray(0);

    texID = loadCubemap();
}
SkyBox::~SkyBox() {}
void SkyBox::draw() {
    glBindVertexArray(vaoHandle);

    // 2. 인덱스 버퍼를 이용해 큐브(총 36개 정점)를 그립니다.
    //    (강의 자료 8페이지 el 배열의 인덱스 개수 = 36개)
    glDrawElements(GL_TRIANGLES, 36, GL_UNSIGNED_INT, 0);

    // 3. 그리기가 끝났으므로 VAO 바인딩을 해제합니다.
    glBindVertexArray(0);
}

GLuint SkyBox::loadCubemap() {
    GLuint texIDF;

    // 1. 큐브맵 타입의 텍스처 ID 생성 (DSA 방식)
    glCreateTextures(GL_TEXTURE_CUBE_MAP, 1, &texIDF);

    // 파일명 뒤에 붙을 접미사(Suffix) 배열 정의 (순서 필수 준수!)
    const char* suffixes[] = { "px", "nx", "py", "ny", "pz", "nz" };

    // 이미지 정보를 담을 변수들
    int width, height, channel;
    // DATA_DIR이 매크로나 상수로 정의되어 있지 않다면 임의의 경로(예: "") 지정 가능
    std::string dataDir = "";

    // 2. 첫 번째 이미지(_px)를 먼저 로드해서 '이미지 가로/세로 크기'를 알아냅니다.
    std::string firstFilename = std::string(suffixes[0]) + ".png";
    std::string firstImagePath = dataDir + "textures/" + firstFilename;

    unsigned char* data = stbi_load(firstImagePath.c_str(), &width, &height, &channel, 0);

    if (data == nullptr) {
        std::cout << "CubeMap 첫 이미지 로드 실패: " << firstImagePath << std::endl;
        return 0;
    }

    // 3. 알아낸 크기를 바탕으로 GPU에 6개 면이 들어갈 전체 메모리 공간을 통째로 예약(Allocate)합니다.
    glTextureStorage2D(texIDF, 1, GL_RGBA8, width, height);

    // 첫 이미지 조각은 크기 확인용이었으므로 메모리 해제
    stbi_image_free(data);

    // 4. 반복문을 돌며 6개의 면을 실제로 채웁니다.
    for (int i = 0; i < 6; i++) {
        // 루프마다 새로 읽을 이미지 정보 변수
        int imgWidth, imgHeight, imgChannel;

        // 각 i(0~5)에 맞는 suffixes[i] 적용해 파일명 생성
        std::string filename = std::string(suffixes[i]) + ".png";
        std::string imagePath = dataDir + "textures/" + filename;

        // 이미지 로드
        unsigned char* image = stbi_load(imagePath.c_str(), &imgWidth, &imgHeight, &imgChannel, 0);

        if (image == nullptr) {
            std::cout << "큐브맵 면 [" << i << "] 로드 실패: " << imagePath << std::endl;
            continue;
        }

        // 할당된 큐브맵 메모리의 특정 면(i번째 레이어)에 이미지 쓰기
        glTextureSubImage3D(
            texIDF,              // 텍스처 ID
            0,                  // 밉맵 레벨 (0)
            0, 0, i,            // xoffset=0, yoffset=0, zoffset=i (i가 0~5번 면을 순서대로 지정)
            imgWidth, imgHeight, 1, // 가로, 세로, depth=1 (한 번에 1장씩 넣으므로)
            GL_RGBA,            // 포맷 (이미지가 PNG(알파 채널 포함)일 때 기준)
            GL_UNSIGNED_BYTE,   // 데이터 타입
            image               // CPU에 로드된 이미지 픽셀 데이터
        );

        // 로드했던 이미지 메모리 해제
        stbi_image_free(image);
    }

    // 5. 텍스처 파라미터 설정 (스카이박스 경계선이 생기는 것을 방지)
    glTextureParameteri(texIDF, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTextureParameteri(texIDF, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTextureParameteri(texIDF, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTextureParameteri(texIDF, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    glTextureParameteri(texIDF, GL_TEXTURE_WRAP_R, GL_CLAMP_TO_EDGE);

    return texIDF; // 완성된 텍스처 ID 반환
}