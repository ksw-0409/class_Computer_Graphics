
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
	m_teapot = nullptr;
	m_plane = nullptr;
	m_sphere = nullptr;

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
	m_shaderNew_plane->BindProgram();
		glm::vec3 camPos1 = m_viewer->getViewPoint();
		glm::vec3 camLook1 = m_viewer->getViewCenter();
		glm::vec3 upvector1 = m_viewer->getUpVector(); //(0,1,0)
		glm::mat4 view1(1.0f);
		view1 = lookAt(camPos1, camLook1, upvector1);
		glm::mat4 model_plane(1.0f);
		model_plane = glm::translate(glm::mat4(1.0f), glm::vec3(0, 0, 0));
		glm::mat4 projection1(1.0f);
		projection1 = perspective(45.0f, 1.0f * m_width / m_height, 0.1f, 500.0f);
		glm::mat4 vm1 = view1 * model_plane;
		glm::mat4 imp1 = glm::inverse(vm1);
		glm::mat3 nmat1 = glm::mat3(glm::transpose(imp1));
		glm::mat4 mvp_plane = projection1 * view1 * model_plane;

		glm::vec4 lightPos_plane=view1*vec4(0, 10, 0, 1); //light position 
		glm::vec3 Ka_plane(0.2f, 0.2f, 0.2f); //Diffuse Object Color 
		glm::vec3 Ia_plane(1, 1, 1); //Diffuse Light Color

		glm::vec3 Kd_plane(0.9f, 0.9f, 0.9f); //Diffuse Object Color 
		glm::vec3 Id_plane(1, 1, 1); //Diffuse Light Color

		glm::vec3 Ks_plane(1, 1, 1); //Diffuse Object Color 
		glm::vec3 Is_plane(1, 1, 1); //Diffuse Light Color

		GLfloat shiness_plane = 180.0f;

		m_shaderNew_plane->SetVector("Light.Position", lightPos_plane);
		m_shaderNew_plane->SetVector("Material.Kd", Kd_plane); //for Kd
		m_shaderNew_plane->SetVector("Light.Id", Id_plane); //for Ld
		m_shaderNew_plane->SetVector("Material.Ka", Ka_plane); //for Kd
		m_shaderNew_plane->SetVector("Light.Ia", Ia_plane); //for Ld
		m_shaderNew_plane->SetVector("Material.Ks", Ks_plane); //for Kd
		m_shaderNew_plane->SetVector("Light.Is", Is_plane); //for Ld
		m_shaderNew_plane->SetFloat("Material.Shiness", shiness_plane);

		m_shaderNew_plane->SetMatrix("vm", vm1);
		m_shaderNew_plane->SetMatrix("nmat", nmat1); //normalMatrix : 3x3 matrix

		m_shaderNew_plane->SetMatrix("mvp_plane", mvp_plane);
		m_plane->draw();

	m_shaderNew_plane->UnbindProgram();

	m_shaderNew_sphere->BindProgram();
		glm::vec3 camPos2 = m_viewer->getViewPoint();
		glm::vec3 camLook2 = m_viewer->getViewCenter();
		glm::vec3 upvector2 = m_viewer->getUpVector(); //(0,1,0)
		glm::mat4 view2(1.0f);
		// 이동
		view2 = lookAt(camPos2, camLook2, upvector2);
		static float angle = 0.0f;
		angle += 0.05f; // 회전 속도

		glm::mat4 model_sphere(1.0f);
		model_sphere = glm::translate(model_sphere, glm::vec3(0, 1, 0));
	
		model_sphere = glm::rotate(model_sphere, glm::radians(-90.0f), glm::vec3(1, 0, 0));

		model_sphere = glm::rotate(
			model_sphere,
			glm::radians(angle),
			glm::vec3(0, 0, 1)
		);

		glm::mat4 projection2(1.0f);
		projection2 = perspective(45.0f, 1.0f * m_width / m_height, 0.1f, 500.0f);
		glm::mat4 vm2 = view2 * model_sphere;
		glm::mat4 imp2 = glm::inverse(vm2);
		glm::mat3 nmat2 = glm::mat3(glm::transpose(imp2));
		glm::mat4 mvp_sphere= projection2 * view2 * model_sphere;

		glm::vec4 lightPos_sphere= view2 * vec4(500, 500, 500, 1); //light position 
		glm::vec3 Ka_sphere(0.3, 0.3, 0.3); //Diffuse Object Color 
		glm::vec3 Ia_sphere(1, 1, 1); //Diffuse Light Color

		glm::vec3 Kd_sphere(1, 1, 1); //Diffuse Object Color 
		glm::vec3 Id_sphere(1, 1, 1); //Diffuse Light Color

		glm::vec3 Ks_sphere(0.3, 0.3, 0.3); //Diffuse Object Color 
		glm::vec3 Is_sphere(1, 1, 1); //Diffuse Light Color

		GLfloat shines_sphere = 180.0f;


		m_shaderNew_sphere->SetVector("Light.Position", lightPos_sphere);
		m_shaderNew_sphere->SetVector("Material.Kd", Kd_sphere); //for Kd
		m_shaderNew_sphere->SetVector("Light.Id", Id_sphere); //for Ld
		m_shaderNew_sphere->SetVector("Material.Ka", Ka_sphere); //for Kd
		m_shaderNew_sphere->SetVector("Light.Ia", Ia_sphere); //for Ld
		m_shaderNew_sphere->SetVector("Material.Ks", Ks_sphere); //for Kd
		m_shaderNew_sphere->SetVector("Light.Is", Is_sphere); //for Ld
		m_shaderNew_sphere->SetFloat("Material.Shiness", shines_sphere);

		m_shaderNew_sphere->SetMatrix("vm", vm2);
		m_shaderNew_sphere->SetMatrix("nmat", nmat2); //normalMatrix : 3x3 matrix

		m_shaderNew_sphere->SetMatrix("mvp_sphere", mvp_sphere);

		glBindTextureUnit(0, tex_sphere);

		m_shaderNew_sphere->SetInt("Tex1", 0);

		m_sphere->draw();
	m_shaderNew_sphere->UnbindProgram();
	
}

MyGlWindow::~MyGlWindow()
{

}


void MyGlWindow::initialize()
{
	m_teapot = std::make_unique<VBOTeapot>(64, glm::mat4(1.0f));
	m_plane = std::make_unique<Plane>();
	m_sphere = std::make_unique<Sphere>(1.0f, 32, 32);

	try {
		m_shaderNew_plane = std::unique_ptr<Program>(Program::GenerateFromFileVsFs("shaders/plane.vert", "shaders/plane.frag"));
		m_shaderNew_sphere = std::unique_ptr<Program>(Program::GenerateFromFileVsFs("shaders/sphere.vert", "shaders/sphere.frag"));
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

	glCreateTextures(GL_TEXTURE_2D, 1, &tex_sphere);
	glTextureParameteri(tex_sphere, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
	glTextureParameteri(tex_sphere, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
	glTextureParameteri(tex_sphere, GL_TEXTURE_WRAP_S, GL_MIRRORED_REPEAT);
	glTextureParameteri(tex_sphere, GL_TEXTURE_WRAP_T, GL_MIRRORED_REPEAT);
	std::string imagePath = std::string(DATA_DIR) + "/textures/earth.jpg";
	int width, height, channel;
	unsigned char* image = stbi_load(imagePath.c_str(), &width, &height, &channel, 0);
	glTextureStorage2D(tex_sphere, 1, GL_RGB8, width, height);
	glTextureSubImage2D(tex_sphere, 0, 0, 0, width, height, GL_RGB, GL_UNSIGNED_BYTE, image);
	glGenerateTextureMipmap(tex_sphere);
	stbi_image_free(image);
}

