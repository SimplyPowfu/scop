#include <iostream>
#include <fstream>
#include <sstream>
#include "pipelineShader.hpp"

GLuint Shader::compileShader(GLenum type, const std::string &source, QOpenGLFunctions *gl)
{
	// 1. Crea l'oggetto shader vuoto nella GPU
	GLuint shader = gl->glCreateShader(type);
	const char* srcPtr = source.c_str();

	// 2. Associa il codice sorgente
	gl->glShaderSource(shader, 1, &srcPtr, nullptr);

	// 3. Compila lo shader
	gl->glCompileShader(shader);

	// 4. Verifica lo stato della compilazione
	GLint success;
	gl->glGetShaderiv(shader, GL_COMPILE_STATUS, &success);
	if (!success)
	{
		GLint logLength = 0;
		gl->glGetShaderiv(shader, GL_INFO_LOG_LENGTH, &logLength);
		std::vector<char> log(logLength);
		gl->glGetShaderInfoLog(shader, logLength, nullptr, log.data());

		std::cerr << "Errore di compilazione Shader ("
				  << (type == GL_VERTEX_SHADER ? "Vertex" : "Fragment") << "):\n"
				  << log.data() << std::endl;

		gl->glDeleteShader(shader);
		return 0;
	}

	return shader;
}

GLuint Shader::createShaderProgram(const std::string &vertexSource, const std::string &fragmentSource, QOpenGLFunctions *gl)
{
	// Compila entrambi gli shader
	std::string readVertex = readToFile(vertexSource);
	std::string readFragment = readToFile(fragmentSource);
	GLuint vertexShader = compileShader(GL_VERTEX_SHADER, readVertex, gl);
	GLuint fragmentShader = compileShader(GL_FRAGMENT_SHADER, readFragment, gl);

	if (!vertexShader || !fragmentShader)
		return 0;

	// 1. Crea il Programma GPU
	GLuint program = gl->glCreateProgram();

	// 2. Collega i due shader al programma
	gl->glAttachShader(program, vertexShader);
	gl->glAttachShader(program, fragmentShader);

	// 3. Esegue il link tra Vertex e Fragment shader
	gl->glLinkProgram(program);

	// 4. Verifica lo stato del linking
	GLint success;
	gl->glGetProgramiv(program, GL_LINK_STATUS, &success);
	if (!success)
	{
		GLint logLength = 0;
		gl->glGetProgramiv(program, GL_INFO_LOG_LENGTH, &logLength);
		std::vector<char> log(logLength);
		gl->glGetProgramInfoLog(program, logLength, nullptr, log.data());

		std::cerr << "Errore di Linking dello Shader Program:\n"
				  << log.data() << std::endl;

		gl->glDeleteProgram(program);
		program = 0;
	}

	// 5. Una volta linkati nel programma, i singoli moduli shader si possono liberare
	gl->glDeleteShader(vertexShader);
	gl->glDeleteShader(fragmentShader);

	return program;
}

std::string Shader::readToFile(std::string filePath)
{
	std::ifstream file(filePath);
	if (!file.is_open())
		throw std::invalid_argument(filePath + " file not found");
	std::stringstream buffer;
	buffer << file.rdbuf();
	return buffer.str();
}

Shader::~Shader() {}