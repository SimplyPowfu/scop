#pragma once

#include <QOpenGLWidget>
#include <QOpenGLExtraFunctions>

class QScopWidget : public QOpenGLWidget, protected QOpenGLExtraFunctions
{
    Q_OBJECT

public:
    explicit QScopWidget(QWidget *parent = nullptr);
    ~QScopWidget() override;

protected:
    void initializeGL() override;
    void resizeGL(int w, int h) override;
    void paintGL() override;

private:
    GLuint _vao = 0;
    GLuint _vbo = 0;
	GLuint _shaderProgram = 0;
	GLuint _uMVPLoc = -1;
	float _angle = 0.0f;
	QTimer* _timer = nullptr;
};