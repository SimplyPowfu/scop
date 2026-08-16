#include "QWidget.hpp"
#include <iostream>

QScopWidget::QScopWidget(QWidget *parent) : QOpenGLWidget(parent)
{
}

void QScopWidget::initializeGL()
{
	initializeOpenGLFunctions();
	glClearColor(0.3f, 0.3f, 0.3f, 1.0f);
	glEnable(GL_DEPTH_TEST);
}

void QScopWidget::resizeGL(int w, int h) 
{
	glViewport(0, 0, w, h);
}

void QScopWidget::paintGL()
{
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
}

QScopWidget::~QScopWidget() {}