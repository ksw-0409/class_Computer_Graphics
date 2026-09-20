
#define GLM_ENABLE_EXPERIMENTAL
#define STB_IMAGE_IMPLEMENTATION
#include "MyGlWindow.h"
#include <vector>
#include"stb_image.h"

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
	m_bunny = nullptr;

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
	glBindTextureUnit(0, tex_bunny);
	//m_shader->use();
	m_shaderNew->BindProgram();

		glm::vec4 lightPos(500, 500, 500, 1); //light position 
		glm::vec3 Ka(0.3, 0.3, 0.3); //Diffuse Object Color 
		glm::vec3 Ia(1, 1, 1); //Diffuse Light Color

		glm::vec3 Kd(1, 1, 1); //Diffuse Object Color 
		glm::vec3 Id(1, 1, 1); //Diffuse Light Color

		glm::vec3 Ks(0.3, 0.3, 0.3); //Diffuse Object Color 
		glm::vec3 Is(1, 1, 1); //Diffuse Light Color

		GLfloat shiness = 10.0f;

		glm::mat4 model(1.0f);
		model = glm::translate(glm::mat4(1.0f), glm::vec3(0, 0, 0));
		
		//it change as we change the camera

		//camera info
		//1. camera pos
		//2. where the camera is looking at (point)
		//3. up vector (0,1,0)
		glm::vec3 camPos = m_viewer->getViewPoint();
		glm::vec3 camLook = m_viewer->getViewCenter();
		glm::vec3 upvector = m_viewer->getUpVector(); //(0,1,0)
		glm::mat4 view(1.0f);
		view = lookAt(camPos, camLook, upvector);

		glm::mat4 projection(1.0f);
		//45.0 : fov(field of view)
		//aspect ratio
		//0.1 : near plane
		//500 : far plane
		projection = perspective(45.0f, 1.0f * m_width / m_height, 0.1f, 500.0f);

		glm::mat4 mvp = projection * view * model;

		glm::mat4 vm = view * model;

		glm::mat4 imp = glm::inverse(vm);
		glm::mat3 nmat = glm::mat3(glm::transpose(imp));


		//send three matrices to GPU

		//glUniformMatrix4fv(m_shader->uniform("model"), 
		//	1, GL_FALSE, glm::value_ptr(model));

		//glUniformMatrix4fv(m_shader->uniform("view"),
		//	1, GL_FALSE, glm::value_ptr(view));

		//glUniformMatrix4fv(m_shader->uniform("projection"),
		//	1, GL_FALSE, glm::value_ptr(projection));

		//glUniformMatrix4fv(m_shader->uniform("mvp"),
		//		1, GL_FALSE, glm::value_ptr(mvp));

		m_shaderNew->SetVector("Light.Position", lightPos);
		m_shaderNew->SetVector("Material.Kd", Kd); //for Kd
		m_shaderNew->SetVector("Light.Id", Id); //for Ld
		m_shaderNew->SetVector("Material.Ka", Ka); //for Kd
		m_shaderNew->SetVector("Light.Ia", Ia); //for Ld
		m_shaderNew->SetVector("Material.Ks", Ks); //for Kd
		m_shaderNew->SetVector("Light.Is", Is); //for Ld
		m_shaderNew->SetFloat("Material.Shiness", shiness);

		m_shaderNew->SetMatrix("vm", vm);
		m_shaderNew->SetMatrix("nmat", nmat); //normalMatrix : 3x3 matrix

		m_shaderNew->SetMatrix("mvp", mvp);

		glBindTextureUnit(0, tex_bunny);

		m_shaderNew->SetInt("Tex1", 0);

		m_bunny->draw();
	//m_shader->disable();
	m_shaderNew->UnbindProgram();
	
}

MyGlWindow::~MyGlWindow()
{

}


void MyGlWindow::initialize()
{
	m_bunny = std::make_unique<MeshBunny>();

	//old
	//m_shader = std::make_unique<ShaderProgram>();

	//m_shader->initFromFiles("shaders/simple.vert", "shaders/simple.frag");


	//m_shader->addUniform("model");
	//m_shader->addUniform("view");
	//m_shader->addUniform("projection");
	//m_shader->addUniform("mvp");

	//new
	try {
		m_shaderNew = std::unique_ptr<Program>(Program::GenerateFromFileVsFs("shaders/simple.vert", "shaders/simple.frag"));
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

	glCreateTextures(GL_TEXTURE_2D, 1, &tex_bunny);
	glTextureParameteri(tex_bunny, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
	glTextureParameteri(tex_bunny, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
	glTextureParameteri(tex_bunny, GL_TEXTURE_WRAP_S, GL_MIRRORED_REPEAT);
	glTextureParameteri(tex_bunny, GL_TEXTURE_WRAP_T, GL_MIRRORED_REPEAT);
	std::string imagePath = std::string(DATA_DIR) + "/textures/baseColor.png";
	int width, height, channel;
	unsigned char* image = stbi_load(imagePath.c_str(), &width, &height, &channel, 0);
	glTextureStorage2D(tex_bunny, 1, GL_RGB8, width, height);
	glTextureSubImage2D(tex_bunny, 0, 0, 0, width, height, GL_RGB, GL_UNSIGNED_BYTE, image);
	glGenerateTextureMipmap(tex_bunny);
	stbi_image_free(image);
}

