
#define GLM_ENABLE_EXPERIMENTAL
#define STB_IMAGE_IMPLEMENTATION
#include "MyGlWindow.h"
#include <vector>

#include <glm/gtx/string_cast.hpp>
#include <glm/gtc/type_ptr.hpp>

static float DEFAULT_VIEW_POINT[3] = { 150, 150, 150 };
static float DEFAULT_VIEW_CENTER[3] = { 0, 0, 0 };
static float DEFAULT_UP_VECTOR[3] = { 0, 1, 0 };

//fix it to use smart pointers
//std::unique_ptr<ShaderProgram> shaderProgram = nullptr;
std::unique_ptr<Program> program = nullptr;

MyGlWindow::MyGlWindow(int w, int h)
//==========================================================================
{

	m_width = w;
	m_height = h;

	glm::vec3 viewPoint(DEFAULT_VIEW_POINT[0], DEFAULT_VIEW_POINT[1], DEFAULT_VIEW_POINT[2]);
	glm::vec3 viewCenter(DEFAULT_VIEW_CENTER[0], DEFAULT_VIEW_CENTER[1], DEFAULT_VIEW_CENTER[2]);
	glm::vec3 upVector(DEFAULT_UP_VECTOR[0], DEFAULT_UP_VECTOR[1], DEFAULT_UP_VECTOR[2]);

	float aspect = (w / (float) h);
	//fix it to use smart pointers
	m_viewer = std::make_unique<Viewer>(viewPoint, viewCenter, upVector, 60.0, aspect);


	initialize();
}

glm::mat4 lookAt(glm::vec3 pos, glm::vec3 look, glm::vec3 up)
{
	glm::vec3 zaxis = glm::normalize(pos - look);
	glm::vec3 xaxis = glm::normalize(glm::cross(up,zaxis));
	glm::vec3 yaxis = glm::normalize(glm::cross(zaxis,xaxis));

	glm::mat4 R;
	
	R[0] = glm::vec4(xaxis.x, yaxis.x, zaxis.x, 0.0f);
	R[1] = glm::vec4(xaxis.y, yaxis.y, zaxis.y, 0.0f);
	R[2] = glm::vec4(xaxis.z, yaxis.z, zaxis.z, 0.0f);
	R[3] = glm::vec4(0.0f,0.0f,0.0f,1.0f);
	
	glm::mat4 T;

	T[0] = glm::vec4(1.0f, 0.0f, 0.0f, 0.0f);
	T[1] = glm::vec4(0.0f, 1.0f, 0.0f, 0.0f);
	T[2] = glm::vec4(0.0f, 0.0f, 1.0f, 0.0f);
	T[3] = glm::vec4(-pos.x, -pos.y, -pos.z, 1.0f);

	
	return R*T;
}


glm::mat4 perspective(float fov, float aspect, float n, float f)
{
	glm::mat4 P(0.0f);

	const float tanHalfFOV = tan(glm::radians(fov) / 2.0f);

	float A = (-f - n) / (f - n);
	float B = (2 * (n * f)) / ( n - f);

	P[0] = glm::vec4(1.0f / (aspect * tanHalfFOV), 0, 0, 0);
	P[1] = glm::vec4(0, 1.0 / tanHalfFOV, 0, 0);
	P[2] = glm::vec4(0, 0, A, -1.0f);
	P[3] = glm::vec4(0, 0, B, 0.0f);

	return P;
}


void MyGlWindow::draw(void)
{
    // 1. 기본 카메라 변수 및 행렬 계산
    glm::vec3 camPos = m_viewer->getViewPoint();
    glm::vec3 camLook = m_viewer->getViewCenter();
    glm::vec3 upvector = m_viewer->getUpVector();

    glm::mat4 view = lookAt(camPos, camLook, upvector);
    glm::mat4 projection = perspective(45.0f, 1.0f * m_width / m_height, 0.1f, 500.0f);

    // 세이더 바인딩 및 공통 큐브맵 텍스처 설정
    sky_shader->BindProgram();
    glBindTextureUnit(0, m_skyBox->texID);
    sky_shader->SetTexture("CubeMapTex", 0);

    // ==========================================
    // [단계 1] 스카이박스(배경) 렌더링
    // ==========================================
    sky_shader->SetBool("DrawSkyBox", GL_TRUE);  // 스카이박스 모드 활성화

    // 스카이박스는 카메라 이동(Translation)을 무시해야 하므로 상위 3x3 행렬만 추출
    glm::mat4 viewSky = glm::mat4(glm::mat3(view));
    glm::mat4 modelSky(1.0f);
    glm::mat4 mvpSky = projection * viewSky * modelSky;
    sky_shader->SetMatrix("MVP", mvpSky);

    glDepthMask(GL_FALSE); // 깊이 버퍼 쓰기 비활성화 (배경이 항상 뒤에 있도록)
    m_skyBox->draw();
    glDepthMask(GL_TRUE);  // 깊이 버퍼 쓰기 다시 활성화

    // ==========================================
    // [단계 2] 버니(오브젝트) 렌더링
    // ==========================================
    sky_shader->SetBool("DrawSkyBox", GL_FALSE); // 오브젝트(반사) 모드로 전환

    // 1) 버니의 월드 변환 행렬 설정
    glm::mat4 modelBunny(1.0f);
    // 정점 변환용 오리지널 MVP 행렬 계산
    glm::mat4 mvpBunny = projection * view * modelBunny;

    // 2) 명세서에 따른 NormalMatrix 계산 
    // 모델 행렬의 역행렬을 구한 뒤 전치(Transpose)합니다.
    glm::mat4 normalMatrixBunny = glm::transpose(glm::inverse(modelBunny));

    // 3) 세이더 요구사항(명세서 이름)에 맞춘 유니폼 변수 전달
    sky_shader->SetMatrix("MVP", mvpBunny);
    sky_shader->SetMatrix("ModelMatrix", modelBunny);
    sky_shader->SetMatrix("NormalMatrix", normalMatrixBunny);

    // 이전 코드의 SetVector를 명세서 이름인 WorldCameraPosition으로 매칭
    // (만약 함수명이 SetVec3 형태라면 라이브러리 구현에 맞춰 변경해 주세요)
    sky_shader->SetVector("WorldCameraPosition", camPos);

    // 크롬 재질 설정 (명세서 가이드: 0.4, 0.4, 0.4)
  //  sky_shader->SetVector("MaterialColor", glm::vec4(0.4f, 0.4f, 0.4f,1.0f));

    // 반사 비율 설정 (예: 0.7f 설정 시 배경 반사 70%, 오리지널 재질 색상 30%)
    sky_shader->SetFloat("ReflectFactor", 0.1);
	sky_shader->SetFloat("EtaR", 0.65f);
	sky_shader->SetFloat("EtaG", 0.67f);
	sky_shader->SetFloat("EtaB", 0.69f);
    // 버니 그리기
    Bunny->draw();

    // 세이더 해제
    sky_shader->UnbindProgram();
}

MyGlWindow::~MyGlWindow()
{

}


void MyGlWindow::initialize()
{
	m_skyBox = std::make_unique<SkyBox>();
	Bunny = std::make_unique<Mesh>();

	try {
		sky_shader = std::unique_ptr<Program>(Program::GenerateFromFileVsFs("shaders/simple.vert", "shaders/simple.frag"));
	}
	catch (const std::runtime_error & e) {
		std::cerr << "Shader Error :" << e.what() << std::endl;
		std::cerr << "Failed to load shader" << std::endl;
		exit(1);
	}
	catch (const std::exception & e) {
		std::cerr << "unexpected Error" << e.what() << std::endl;
		exit(1);
	}
}

