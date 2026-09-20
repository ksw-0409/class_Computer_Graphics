
#define GLM_ENABLE_EXPERIMENTAL
#include "MyGlWindow.h"
#include <vector>

#include <glm/gtx/string_cast.hpp>
#include <glm/gtc/type_ptr.hpp>

static float DEFAULT_VIEW_POINT[3] = { 5, 5, 5 };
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
		glm::mat4 model(1.0f);
		model = glm::translate(glm::mat4(1.0f), glm::vec3(0, 0, 0));
		// 1. camera pos
		// 2. where the camera is lookiong at (point)
		// 3. up vector: (0, 1, 0)
		glm::vec3 camPos = m_viewer->getViewPoint();
		glm::vec3 camLook = m_viewer->getViewCenter();
		glm::vec3 upVector = m_viewer->getUpVector();
		glm::mat4 view(1.0f);
		view = lookAt(camPos, camLook, upVector);
		//
		glm::mat4 projection(1.0f);
		//45.0 fov(field of view)
		//aspect ratio
		//0.1 neer plane
		//500 far plane 
		projection = perspective(45.0f, 1.0f * m_width / m_height, 0.1f, 500.0f);
		glm::mat4 mview = view * model; 
		glm::mat4 mvp = projection * view * model;

		glm::mat4 sphereModel = glm::translate(glm::mat4(1.0f), glm::vec3(5.0f,3.0f, 0.0f));
		glm::mat4 sphereMview = view * sphereModel;
		glm::mat4 sphereMvp = projection * sphereMview;


		glm::mat4 teapotModel = glm::rotate(glm::mat4(1.0f), glm::radians(-90.0f), glm::vec3(1.0f, 0.0f, 0.0f));
		glm::mat4 teapotMview = view * teapotModel;
		glm::mat4 teapotMvp = projection * teapotMview;
	
		//spot info
		glm::vec4 spotPos(6, 10, 2,1);
		glm::vec3 spotDirEye = glm::normalize(glm::vec3(view * glm::vec4(glm::vec3(0,0,0) - glm::vec3(spotPos), 0.0f)));
		spotPos = view * spotPos;
		glm::vec3 spotIntensity(1, 1, 1);
		float spotExponent= 10.0;
		float spotCutoff= glm::radians(30.0f);
		float spotInnercutoff = glm::radians(30 * 0.7);
		
		glm::vec3 Kd(0.7f, 0.7f, 0.7f); 
		glm::vec3 Ka(0.05f, 0.05f, 0.05f);
		glm::vec3 Ks(0.5f, 0.5f, 0.5f);
		float Shininess = 20.0f;

		glm::mat4 ivm = glm::inverse(mview);
		glm::mat3 nM = glm::mat3(glm::transpose(ivm));

		glm::mat4 sphereimvp = glm::inverse(sphereMview);
		glm::mat3 sphernmat = glm::mat3(glm::transpose(sphereimvp));  //normal matrix in camera coord

		glm::mat4 teapotimvp = glm::inverse(teapotMview);
		glm::mat3 teapotnmat = glm::mat3(glm::transpose(teapotimvp));  //normal matrix in camera coord

		floorShader->BindProgram();
			floorShader->SetVector("spot.position", spotPos);
			floorShader->SetVector("spot.intensity", spotIntensity);
			floorShader->SetVector("spot.direction", spotDirEye);
			floorShader->SetFloat("spot.exponent", spotExponent);
			floorShader->SetFloat("spot.cutoff", spotCutoff);
			floorShader->SetFloat("spot.innercutoff", spotInnercutoff);

			floorShader->SetVector("Material.Ka", Ka); //ka
			floorShader->SetVector("Material.Kd", Kd); //kd
			floorShader->SetVector("Material.Ks", Ks); //ks
			floorShader->SetFloat("Material.Shininess", Shininess);
			
			floorShader->SetMatrix("ModelViewMatrix", mview);  //modelView : 4x4 matrix
			floorShader->SetMatrix("normalMatrix", nM);  //normalMatrix : 3x3 matrix
			floorShader->SetMatrix("mvp", mvp);
			floor->draw();

		floorShader->UnbindProgram();

		teapotShader->BindProgram();
			teapotShader->SetVector("spot.position", spotPos);
			teapotShader->SetVector("spot.intensity", spotIntensity);
			teapotShader->SetVector("spot.direction", spotDirEye);
			teapotShader->SetFloat("spot.exponent", spotExponent);
			teapotShader->SetFloat("spot.cutoff", spotCutoff);
			teapotShader->SetFloat("spot.innercutoff", spotInnercutoff);

			teapotShader->SetVector("Material.Ka", Ka); //ka
			teapotShader->SetVector("Material.Kd", Kd); //kd
			teapotShader->SetVector("Material.Ks", Ks); //ks
			teapotShader->SetFloat("Material.Shininess", Shininess);

			teapotShader->SetMatrix("ModelViewMatrix", mview);  //modelView : 4x4 matrix
			teapotShader->SetMatrix("normalMatrix", teapotnmat);  //normalMatrix : 3x3 matrix
			teapotShader->SetMatrix("mvp", teapotMvp);
			m_teapot->draw();
		teapotShader->UnbindProgram();

		sphereShader->BindProgram();
			sphereShader->SetVector("spot.position", spotPos);
			sphereShader->SetVector("spot.intensity", spotIntensity);
			sphereShader->SetVector("spot.direction", spotDirEye);
			sphereShader->SetFloat("spot.exponent", spotExponent);
			sphereShader->SetFloat("spot.cutoff", spotCutoff);
			sphereShader->SetFloat("spot.innercutoff", spotInnercutoff);

			sphereShader->SetVector("Material.Ka", Ka); //ka
			sphereShader->SetVector("Material.Kd", Kd); //kd
			sphereShader->SetVector("Material.Ks", Ks); //ks
			sphereShader->SetFloat("Material.Shininess", Shininess);

			sphereShader->SetMatrix("ModelViewMatrix", mview);  //modelView : 4x4 matrix
			sphereShader->SetMatrix("normalMatrix", sphernmat);  //normalMatrix : 3x3 matrix
			sphereShader->SetMatrix("mvp", sphereMvp);
			m_sphere->draw();
		sphereShader->UnbindProgram();
}

MyGlWindow::~MyGlWindow()
{

}

void MyGlWindow::initialize()
{
	floor = std::make_unique<MyPlane>();
	floor->setup(200, 20);
	m_sphere = std::make_unique<Sphere>(1.0f, 30, 30);
	m_teapot = std::make_unique<VBOTeapot>(64, glm::mat4(1.0f));
	try{
		floorShader = std::unique_ptr<Program>(Program::GenerateFromFileVsFs("shaders/simple.vert", "shaders/simple.frag"));
		teapotShader = std::unique_ptr<Program>(Program::GenerateFromFileVsFs("shaders/teapot.vert", "shaders/teapot.frag"));
		sphereShader = std::unique_ptr<Program>(Program::GenerateFromFileVsFs("shaders/sphere.vert", "shaders/sphere.frag"));
	}

	catch (const std::runtime_error &e) {	
		std::cerr << "Shader Error " << e.what() << std::endl;
		std::cerr << "Failed to load shader" << std::endl;
		exit(1);
	}
	catch (const std::exception &e) {
		std::cerr << "unexpcted Error " << e.what() << std::endl;
		exit(1);
	}
}

