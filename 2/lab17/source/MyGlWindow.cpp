
#define GLM_ENABLE_EXPERIMENTAL
#define STB_IMAGE_IMPLEMENTATION
#include "MyGlWindow.h"
#include <vector>

#include <glm/gtx/string_cast.hpp>
#include <glm/gtc/type_ptr.hpp>

static float DEFAULT_VIEW_POINT[3] = { 70, 70, 70 };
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
	m_mesh = nullptr;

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
	m_shaderNew_viking->BindProgram();
		glm::vec3 camPos2 = m_viewer->getViewPoint();
		glm::vec3 camLook2 = m_viewer->getViewCenter();
		glm::vec3 upvector2 = m_viewer->getUpVector(); //(0,1,0)
		glm::mat4 view2(1.0f);
		view2 = lookAt(camPos2, camLook2, upvector2);
		
		glm::mat4 model_viking(1.0f);
		model_viking = glm::translate(model_viking, glm::vec3(0, 1, 0));
	

		glm::mat4 projection2(1.0f);
		projection2 = perspective(45.0f, 1.0f * m_width / m_height, 0.1f, 500.0f);
		glm::mat4 vm2 = view2 * model_viking;
		glm::mat4 imp2 = glm::inverse(vm2);
		glm::mat3 nmat2 = glm::mat3(glm::transpose(imp2));
		glm::mat4 mvp_viking = projection2 * view2 * model_viking;

		glm::vec4 lightPos_sphere= view2 * glm::vec4(500, 500, 500, 1); //light position 
		// 1. 오브젝트 자체의 색상 (Material) - 화사하고 밝은 색상이 툰 셰이딩에 잘 묻어납니다.
		glm::vec3 Kd_sphere(0.2f, 0.8f, 0.6f);  // 예: 화사한 민트/에메랄드 그린
		glm::vec3 Ka_sphere(0.1f, 0.4f, 0.3f);  // 어두운 영역(그늘)의 색상 (Kd의 절반 이하 추천)

		// 2. 광원의 밝기 (Light) - 단계를 확실하게 나누기 위해 백색광을 강하게 줍니다.
		glm::vec3 Id_sphere(1.0f, 1.0f, 1.0f);  // 셰이더의 Light.LightIntensity로 들어갈 값

		// 3. 신이니스 (만약 스펙큘러를 완전히 안 쓰더라도 에러 방지용 기본값 세팅)
		float shines_sphere = 32.0f;


		if (m_mesh) { 
			glEnable(GL_CULL_FACE);
			glCullFace(GL_FRONT); // 앞면 컬링 -> 뒷면만 그림
			m_shaderNew_viking2->BindProgram();
			// 실루엣 버텍스 셰이더에 필요한 유니폼 전송
			m_shaderNew_viking2->SetMatrix("mvp", mvp_viking);
			m_shaderNew_viking2->SetFloat("outlineThickness", 0.6f); // 외곽선 두께
			m_mesh->draw(); // 뚱뚱한 검은색 주전자(또는 버니) 렌더링
			m_shaderNew_viking2->UnbindProgram();
		}

		// --------------------------------------------------------
		// [STEP 2] 알맹이 채우기 (Shader 1: Toon / Phong 반반)
		// --------------------------------------------------------
		if (m_mesh) { 
			glCullFace(GL_BACK); 

			m_shaderNew_viking->BindProgram();

			// 툰/퐁 셰이더에 필요한 모든 데이터 전송
			m_shaderNew_viking->SetVector("Light.Position", lightPos_sphere);
			m_shaderNew_viking->SetVector("Light.LightIntensity", Id_sphere);
			m_shaderNew_viking->SetVector("Material.Ka", Ka_sphere);
			m_shaderNew_viking->SetVector("Material.Kd", Kd_sphere);
			m_shaderNew_viking->SetFloat("Material.Shininess", shines_sphere);
			m_shaderNew_viking->SetVector("resolution", glm::vec2(m_width, m_height));
			m_shaderNew_viking->SetMatrix("ModelViewMatrix", vm2);
			m_shaderNew_viking->SetMatrix("normalMatrix", nmat2);
			m_shaderNew_viking->SetMatrix("mvp", mvp_viking);

			m_mesh->draw(); // 원래 크기의 알맹이 덮어쓰기

			m_shaderNew_viking->UnbindProgram();
		}
	m_shaderNew_viking->UnbindProgram();
	
}

MyGlWindow::~MyGlWindow()
{

}

void MyGlWindow::initialize()
{
	m_mesh = std::make_unique<Mesh>();

	try {
		m_shaderNew_viking = std::unique_ptr<Program>(Program::GenerateFromFileVsFs("shaders/bunny.vert", "shaders/bunny.frag"));
		m_shaderNew_viking2= std::unique_ptr<Program>(Program::GenerateFromFileVsFs("shaders/bunny2.vert", "shaders/bunny2.frag"));
	}
	catch (const std::runtime_error& e) {
		std::cerr << "Shader Error :" << e.what() << std::endl;
		std::cerr << "Failed to load shader" << std::endl;
		exit(1);
	}
	catch (const std::exception& e) {
		std::cerr << "unexpected Error" << e.what() << std::endl;
		exit(1);
	}

	
}
