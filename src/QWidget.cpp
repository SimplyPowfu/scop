#include <iostream>
#include "QWidget.hpp"
#include "pipelineShader.hpp"
#include "Matrix4.hpp"
#include <QTimer>

QScopWidget::QScopWidget(QWidget *parent) : QOpenGLWidget(parent)
{
	_timer = new QTimer(this);
	connect(_timer, &QTimer::timeout, this, [this]() {
        _angle += 0.02f;
        update();
    });
	_timer->start(16);
}

void QScopWidget::initializeGL()
{
	initializeOpenGLFunctions();
	glClearColor(0.3f, 0.3f, 0.3f, 1.0f);
	glEnable(GL_DEPTH_TEST);

	// triangolo test
	float vertices[] = {
		// triangolo 1
		-0.5f, -0.5f, 0.0f,
		0.5f, -0.5f, 0.0f,
		0.5f,  0.5f, 0.0f,

		// triangolo 2
		-0.5f, -0.5f, 0.0f,
		0.5f,  0.5f, 0.0f,
		-0.5f,  0.5f, 0.0f
	};

	glGenVertexArrays(1, &_vao);
	glGenBuffers(1, &_vbo);

	glBindVertexArray(_vao);

	glBindBuffer(GL_ARRAY_BUFFER, _vbo);
	glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);
	glEnableVertexAttribArray(0);

	glBindVertexArray(0);

	Shader shader;

	_shaderProgram = shader.createShaderProgram("shaders/vertex.glsl", "shaders/fragment.glsl", this);

	_uMVPLoc =  glGetUniformLocation(_shaderProgram, "u_MVP");
	if (_uMVPLoc == -1)
		throw std::invalid_argument("u_MVP non trovato");
}

void QScopWidget::resizeGL(int w, int h)
{
	glViewport(0, 0, w, h);
}

void QScopWidget::paintGL()
{
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
	glUseProgram(_shaderProgram);

    float aspect = (float)width() / (float)(height() > 0 ? height() : 1);
    float fov_rad = 45.0f * (3.1415926535f / 180.0f);

    Matrix4 proj = Matrix4::perspective(fov_rad, aspect, 0.1f, 100.0f);
	Matrix4 view = Matrix4::translation(0.0f, 0.0f, -2.5f);
	Matrix4 model = Matrix4::rotationY(_angle);
	Matrix4 mvp = proj * view * model;
	glUniformMatrix4fv(_uMVPLoc, 1, GL_FALSE, mvp.data());
	glBindVertexArray(_vao);
	glDrawArrays(GL_TRIANGLES, 0, 6);
	glBindVertexArray(0);
}

QScopWidget::~QScopWidget()
{
	glDeleteVertexArrays(1, &_vao);
	glDeleteBuffers(1, &_vbo);
	glDeleteProgram(_shaderProgram);
}