#pragma once

#include <QOpenGLExtraFunctions>

class Shader
{
public:
	Shader() = default;
	~Shader();
	GLuint createShaderProgram(const std::string &vertexSource, const std::string &fragmentSource, QOpenGLFunctions *gl);

private:
	std::string _vertexSource;
	std::string _fragmentSource;
	GLuint compileShader(GLenum type, const std::string &source, QOpenGLFunctions *gl);
	std::string readToFile(std::string filePath);
};