#include <stdio.h>
#include <GL\glew.h>
#include <GLFW\glfw3.h>


const GLint WIDTH = 1024, HEIGHT = 768;

//VAO lista que armazena valore como o VBO
// VBO o dado que será armazenada em VAO, como valores de pos de elementos cores, etc.
//VAO VBO
GLuint VAO, VBO, shaderProgram;

static const char* vertexShader = "	                    \n\
#version 330						                    \n\
									                    \n\
layout(location=0) in vec2 pos;		                    \n\
                                                        \n\
void main() {                                           \n\
	gl_Position = vec4(pos.x, pos.y, 0.0,  1.0);        \n\
}                                                       \n\
";

static const char* fragmentShader = "	                \n\
#version 330						                    \n\
									                    \n\
uniform in vec3 triColor;		                        \n\
                                                        \n\
void main() {                                           \n\
	color = vec4(triColor, 1.0);                        \n\
}                                                       \n\
";


void criaTriangulo() {
	GLfloat vertices[] = {
		0.0f, 1.0f, //Vertice 1
		-1.0f, -1.0f, //Vertice 2
		1.0f, -1.0f //Vertice 3
	};

	//avisa para onde apontar na memoria
	glGenVertexArrays(1, &VAO);
	glBindVertexArray(VAO);

	//inicializa VBOs nesse espaço alocado de VAO
	glGenBuffers(1, &VBO);
	glBindBuffer(GL_ARRAY_BUFFER, VBO);

	//Passa dado que será renderizado, tipo e valores do elementos
	glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);
	//Como trabalhar com os elementos
	glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 0, 0);
	glEnableVertexAttribArray(0);//Location 

	//Reseta ponteiros
	glBindBuffer(GL_ARRAY_BUFFER, 0);
	glBindVertexArray(0);

}

void adicionaTriangulo(GLuint program, const char* shaderCode, GLenum type) {
	GLuint _shader = glCreateShader(type);
	
	//Converte char para GL_CHAR
	const GLchar* code[1];
	code[0] = shaderCode;
	
	glShaderSource(_shader, 1, code, NULL);
	glCompileShader(_shader);

	//tratar erros

	//Insere o shader criado no programa que foi compilado 
	glAttachShader(program, _shader);

}

void adicionaPrograma() {
	shaderProgram = glCreateProgram();
	if (!shaderProgram) {
		printf("Erro ao criar programa!");
		return;
	}

	adicionaTriangulo(shaderProgram, vertexShader, GL_VERTEX_SHADER);
	adicionaTriangulo(shaderProgram, fragmentShader, GL_FRAGMENT_SHADER);

	glLinkProgram(shaderProgram);
}

int main() {
	//iniciar o GLFW

	if (!glfwInit()) {
		printf("GLFW Não foi inciado");
		glfwTerminate();
		return 1;
	}

	glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
	glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
	glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
	glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);

	GLFWwindow *window = glfwCreateWindow(WIDTH, HEIGHT, "OpenGL", NULL, NULL);
	
	if (!window) {
		printf("Erro ao cirar a janela");
		glfwTerminate();
		return 1;
	}

	int bufferWidth, bufferHeigth;
	glfwGetFramebufferSize(window, &bufferWidth, &bufferHeigth);
	glfwMakeContextCurrent(window);

	glewExperimental = GL_TRUE;

	if (glewInit() != GLEW_OK) {
		printf("Erro ao iniciar Glew");
		glfwDestroyWindow(window);
		glfwTerminate();
		return 1;
	}

	glViewport(0, 0, bufferWidth, bufferHeigth);

	while (!glfwWindowShouldClose(window)) {
		glClearColor(0.0f, 1.0f, 1.0f, 1.0f);
		glfwPollEvents();
		glClear(GL_COLOR_BUFFER_BIT);
		glfwSwapBuffers(window);
	}

	glfwDestroyWindow(window);
	glfwTerminate();
	return 0;
}