#pragma once

#include <QOpenGLWidget>
#include <QOpenGLFunctions>

class QScopWidget : public QOpenGLWidget, protected QOpenGLFunctions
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
    GLuint _shaderProgram = 0;
    GLuint _vao = 0;
    GLuint _vbo = 0;

    GLint _uMVPLoc = -1;
    float _rotationAngle = 0.0f;
    QTimer* _timer = nullptr;
};