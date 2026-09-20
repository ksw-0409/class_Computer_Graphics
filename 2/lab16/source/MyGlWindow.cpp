
#define GLM_ENABLE_EXPERIMENTAL
#define STB_IMAGE_IMPLEMENTATION
#include "MyGlWindow.h"
#include <vector>
#include"stb_image.h"	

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
		glm::vec3 Ka_sphere(0.3, 0.3, 0.3); //Diffuse Object Color 
		glm::vec3 Ia_sphere(1, 1, 1); //Diffuse Light Color

		glm::vec3 Kd_sphere(1, 1, 1); //Diffuse Object Color 
		glm::vec3 Id_sphere(1, 1, 1); //Diffuse Light Color

		glm::vec3 Ks_sphere(0.3, 0.3, 0.3); //Diffuse Object Color 
		glm::vec3 Is_sphere(1, 1, 1); //Diffuse Light Color

		GLfloat shines_sphere = 180.0f;


		m_shaderNew_viking->SetVector("Light.Position", lightPos_sphere);
		m_shaderNew_viking->SetVector("Material.Kd", Kd_sphere); //for Kd
		m_shaderNew_viking->SetVector("Light.Id", Id_sphere); //for Ld
		m_shaderNew_viking->SetVector("Material.Ka", Ka_sphere); //for Kd
		m_shaderNew_viking->SetVector("Light.Ia", Ia_sphere); //for Ld
		m_shaderNew_viking->SetVector("Material.Ks", Ks_sphere); //for Kd
		m_shaderNew_viking->SetVector("Light.Is", Is_sphere); //for Ld
		m_shaderNew_viking->SetFloat("Material.Shiness", shines_sphere);

		m_shaderNew_viking->SetMatrix("vm", vm2);
		m_shaderNew_viking->SetMatrix("nmat", nmat2); //normalMatrix : 3x3 matrix

		m_shaderNew_viking->SetMatrix("mvp_sphere", mvp_viking);

		glBindTextureUnit(0, tex_ogre);
		glBindTextureUnit(1, normalMapLoc);

		m_shaderNew_viking->SetInt("Tex1", 0);
		m_shaderNew_viking->SetInt("NormalMap", 1);

		m_mesh->draw();
	m_shaderNew_viking->UnbindProgram();
	
}

MyGlWindow::~MyGlWindow()
{

}

void MyGlWindow::initialize()
{
	m_mesh = std::make_unique<Mesh>();

	try {
		m_shaderNew_viking = std::unique_ptr<Program>(Program::GenerateFromFileVsFs("shaders/viking.vert", "shaders/viking.frag"));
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

	// [수정] 픽셀 데이터 정렬 기준을 1바이트로 변경하여 밀림 현상 원천 차단
	glPixelStorei(GL_UNPACK_ALIGNMENT, 1);

	int width, height, channel;

	// ==========================================
	// 1. 베이스 컬러 텍스처 로드 (tex_ogre)
	// ==========================================
	glCreateTextures(GL_TEXTURE_2D, 1, &tex_ogre);
	glTextureParameteri(tex_ogre, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
	glTextureParameteri(tex_ogre, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR); // [수정] 밉맵용 필터 적용
	glTextureParameteri(tex_ogre, GL_TEXTURE_WRAP_S, GL_MIRRORED_REPEAT);
	glTextureParameteri(tex_ogre, GL_TEXTURE_WRAP_T, GL_MIRRORED_REPEAT);

	std::string imagePath = std::string(DATA_DIR) + "/textures/Rock064_1K-PNG_Color.png";

	stbi_set_flip_vertically_on_load(true);
	// [수정] 맨 뒤 인자를 4로 주어 무조건 RGBA 포맷 데이터로 로드
	unsigned char* image = stbi_load(imagePath.c_str(), &width, &height, &channel, 4);
	if (!image) {
		std::cerr << "Texture Load Failed" << std::endl;
	}

	// [수정] 내부 포맷과 데이터 포맷을 RGBA 기준으로 통합하여 데이터 밀림 완전 제거
	glTextureStorage2D(tex_ogre, 1, GL_RGBA8, width, height);
	glTextureSubImage2D(tex_ogre, 0, 0, 0, width, height, GL_RGBA, GL_UNSIGNED_BYTE, image);
	glGenerateTextureMipmap(tex_ogre);
	stbi_image_free(image);

	// ==========================================
	// 2. 노말 맵 텍스처 로드 (normalMapLoc)
	// ==========================================
	glCreateTextures(GL_TEXTURE_2D, 1, &normalMapLoc);
	glTextureParameteri(normalMapLoc, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
	glTextureParameteri(normalMapLoc, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR); // [수정] 밉맵용 필터 적용
	glTextureParameteri(normalMapLoc, GL_TEXTURE_WRAP_S, GL_MIRRORED_REPEAT);
	glTextureParameteri(normalMapLoc, GL_TEXTURE_WRAP_T, GL_MIRRORED_REPEAT);

	std::string normalPath = std::string(DATA_DIR) + "/textures/Rock064_1K-PNG_NormalGL.png";

	stbi_set_flip_vertically_on_load(true); // [수정] 안전하게 다시 한 번 수직 반전 선언
	// [수정] 맨 뒤 인자를 4로 주어 무조건 RGBA 포맷 데이터로 로드
	unsigned char* normalImage = stbi_load(normalPath.c_str(), &width, &height, &channel, 4);
	if (!normalImage) {
		std::cerr << "Normal Map Load Failed" << std::endl;
	}

	// [수정] 내부 포맷과 데이터 포맷을 RGBA 기준으로 통합
	glTextureStorage2D(normalMapLoc, 1, GL_RGBA8, width, height);
	glTextureSubImage2D(normalMapLoc, 0, 0, 0, width, height, GL_RGBA, GL_UNSIGNED_BYTE, normalImage);
	glGenerateTextureMipmap(normalMapLoc);
	stbi_image_free(normalImage);
}
