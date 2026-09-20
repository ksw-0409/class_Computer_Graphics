
#define GLM_ENABLE_EXPERIMENTAL 
#include "MyGlWindow.h"
#include <glm/gtc/type_ptr.hpp>
#include <glm/gtx/string_cast.hpp>

MyGlWindow::MyGlWindow(int w, int h)

//==========================================================================
{
	m_width = w;
	m_height = h;

	setupBuffer();
	
}




void MyGlWindow::setupBuffer()
{	

	shaderProgram = std::make_unique<ShaderProgram>();
	
	//load shaders vert -> vertex shader / frag -> fragment shader
	shaderProgram->initFromFiles("shaders/simple.vert", "shaders/simple.frag");	
	shaderProgram->addUniform("Model");
	/*
	const float vertexPostion[] = {
		-0.1f,-0.1f,0.0f,1.0f,
		0.1f,-0.1f,0.0f,1.0f,
		-0.1f,0.1f,0.0f,1.0f,


		0.1f,-0.1f,0.0f,1.0f,
		0.1f,0.1f,0.0f,1.0f,
		-0.1f,0.1f,0.0f,1.0f
	};
	
	const float vertexColor[] = {
		1.0f,0.0f,0.0f, //r g b 
		0.0f,1.0f,0.0f,
		0.0f,0.0f,1.0f,
		0.0f,1.0f,0.0f,
		1.0f,0.0f,0.0f,
		0.0f,0.0f,1.0f
	};
	*/
	const float vertex[] = {
			-0.1f,-0.1f,0.0f, 1.0f,0.0f,0.0f, //position x y z color r g b 
			0.1f,-0.1f,0.0f, 0.0f,1.0f,0.0f,
			-0.1f,0.1f,0.0f,0.0f,0.0f,1.0f,

			0.1f,-0.1f,0.0f,0.0f,1.0f,0.0f,
			0.1f,0.1f,0.0f,	1.0f,0.0f,0.0f,
			-0.1f,0.1f,0.0f,0.0f,0.0f,1.0f
	};
	//setup buffer 
	//1: non- DSA 
	/*
	//vao: create Vartex array Object 
	glGenVertexArrays(1, &vaoHandler);
	glBindVertexArray(vaoHandler); //bind 난 이걸 이용할래 
	//VBO : vertex buffer Object 
	//VBO: vertex의 속성값을 저장 ( 두개 : vertexPosition, vertexColor)
	glGenBuffers(1,&vbo_position); //vbo 만들기  
	glBindBuffer(GL_ARRAY_BUFFER, vbo_position); // vbo를 이용할거다 
	glBufferData(GL_ARRAY_BUFFER, sizeof(vertexPostion), vertexPostion,GL_STATIC_DRAW);
	glVertexAttribPointer(
		0, //attribute # (0:position)
		4, //# of elements per vertex(x,y,z,w)
		GL_FLOAT,//data type
		GL_FALSE,//noramlize 여부
		0,		//stride
		0		//offset
	);
	glEnableVertexAttribArray(0);

	glGenBuffers(1, &vbo_color); //vbo 만들기  
	glBindBuffer(GL_ARRAY_BUFFER, vbo_color); // vbo를 이용할거다 
	glBufferData(GL_ARRAY_BUFFER, sizeof(vertexColor), vertexColor, GL_STATIC_DRAW);
	glVertexAttribPointer(
		1, //attribute # (1:color)
		3, 
		GL_FLOAT,//data type
		GL_FALSE,//noramlize 여부
		0,		//stride
		0		//offset
	);
	glEnableVertexAttribArray(1);
	glBindVertexArray(0); // bind 클로즈 
	*/
	//2: DSA ->new
	/*
	glCreateVertexArrays(1, &vaoHandler);  //vao, DSA funtions
	glCreateBuffers(1, &vbo_position); //vbo 
	glCreateBuffers(1, &vbo_color); //vbo
	
	//데이타를 cpu->gpu로 보냄 
	glNamedBufferData(
		vbo_position, //vbo
		sizeof(vertexPostion), //size
		vertexPostion, //pointer
		GL_STATIC_DRAW); //usage

	glVertexArrayVertexBuffer(
		vaoHandler, //vao
		0, //vbo index 
		vbo_position, //vbo
		0, //offset 데이터 시작점에서 얼마나 떨어져 있는지 
		sizeof(float)*4 //stride 
		);

	glNamedBufferData(
		vbo_color, //vbo
		sizeof(vertexColor), //size
		vertexColor, //pointer
		GL_STATIC_DRAW); //usage

	glVertexArrayVertexBuffer(
		vaoHandler, //vao
		1, //vbo index 
		vbo_color, //vbo
		0, //offset 데이터 시작점에서 얼마나 떨어져 있는지 
		sizeof(float) * 3 //stride 
	);

	glVertexArrayAttribFormat(
		vaoHandler, //vao
		0, //attribut index
		4, //data per vertex
		GL_FLOAT, //data type
		GL_FALSE, //nomalize 
		0 //상대적 offset : binding index로 부터 상대적인 offset 0은 바로 시작 의미 
	);
	glVertexArrayAttribBinding(vaoHandler, 0, 0); //vao, attribudte index , binding index
	glEnableVertexArrayAttrib(vaoHandler, 0); //enable: attributte 0
	glVertexArrayAttribFormat(
		vaoHandler, //vao
		1, //attribut index
		3, //data per vertex
		GL_FLOAT, //data type
		GL_FALSE, //nomalize 
		0 //상대적 offset
	);
	glVertexArrayAttribBinding(vaoHandler, 1, 1);
	glEnableVertexArrayAttrib(vaoHandler, 1);
	*/
	//3. interleaved 
	/*
	glGenVertexArrays(1, &vaoHandler);
	glBindVertexArray(vaoHandler); //bind 난 이걸 이용할래 
	//VBO : vertex buffer Object 
	//VBO: vertex의 속성값을 저장 ( 두개 : vertexPosition, vertexColor)
	glGenBuffers(1, &vbo_vertex); //vbo 만들기  
	glBindBuffer(GL_ARRAY_BUFFER, vbo_vertex); // vbo를 이용할거다 
	glBufferData(GL_ARRAY_BUFFER, sizeof(vertex), vertex, GL_STATIC_DRAW);
	glVertexAttribPointer(
		0, //attribute # (0:position)
		3, 
		GL_FLOAT,//data type
		GL_FALSE,//noramlize 여부
		sizeof(float)*6,		//stride
		(void*)0		//offset void 형만받는다 
	);
	glVertexAttribPointer(
		1, //attribute # (color)
		3,
		GL_FLOAT,//data type
		GL_FALSE,//noramlize 여부
		sizeof(float)*6,		//stride
		(void*)(sizeof(float)*3)	//offset
	);
	glEnableVertexAttribArray(0);
	glEnableVertexAttribArray(1);

	glBindVertexArray(0); // bind 클로즈 
	*/
	//dsa interleaved
	glCreateVertexArrays(1, &vaoHandler);  //vao, DSA funtions
	glCreateBuffers(1, &vbo_vertex); //vbo 
	
	//데이타를 cpu->gpu로 보냄 
	glNamedBufferData(
		vbo_vertex, //vbo
		sizeof(vertex), //size
		vertex, //pointer
		GL_STATIC_DRAW); //usage

	glVertexArrayVertexBuffer(
		vaoHandler, //vao
		0, //vbo index 
		vbo_vertex, //vbo
		0, //offset 데이터 시작점에서 얼마나 떨어져 있는지 
		sizeof(float)*6 //stride 
		);

	glVertexArrayAttribFormat(
		vaoHandler, //vao
		0, //attribut index
		3, //data per vertex
		GL_FLOAT, //data type
		GL_FALSE, //nomalize 
		0 //상대적 offset : binding index로 부터 상대적인 offset 0은 바로 시작 의미 
	);
	glVertexArrayAttribBinding(vaoHandler, 0, 0); //vao, attribudte index , binding index
	glEnableVertexArrayAttrib(vaoHandler, 0); //enable: attributte 0

	glVertexArrayAttribFormat(
		vaoHandler, //vao
		1, //attribut index
		3, //data per vertex
		GL_FLOAT, //data type
		GL_FALSE, //nomalize 
		sizeof(float)*3 //상대적 offset
	);
	glVertexArrayAttribBinding(vaoHandler, 1, 0);
	glEnableVertexArrayAttrib(vaoHandler, 1);

	//4x4 identity matrix
	glm::mat4 model = glm::mat4(1.0f);
	model=glm::translate(glm::mat4(1.0f), glm::vec3(0.2f, 0, 0));

	//unifrom 으로 변경 후에 gpu로 보내기 
	shaderProgram->use();
		glUniformMatrix4fv(shaderProgram->uniform("Model"), 1, GL_FALSE, glm::value_ptr(model));
	shaderProgram->disable();
}

void MyGlWindow::draw(void)
{
	//어디 그릴지 
	glViewport(0, 0, m_width, m_height); //0 , 0 -> 시작위치 , m_width m_height ->size
	
	shaderProgram->use();

		//vao binding vao가 여러개 있을수있는데 그리고자하는 vao 를 바인딩 
		glBindVertexArray(vaoHandler);
					//primitive , startionindex ,# number of vertex 
		glDrawArrays(GL_TRIANGLES, 0, 6);

	shaderProgram->disable();

}
