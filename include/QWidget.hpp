#pragma once

#include <QOpenGLWidget>
#include <QOpenGLExtraFunctions>

#include <QKeyEvent>
#include <QMouseEvent>
#include <QWheelEvent>

#include <QPoint>
#include <QTimer>

#include <QPainter>
#include <QFont>
#include <QColor>

#include "Mesh.hpp"

class QScopWidget : public QOpenGLWidget, protected QOpenGLExtraFunctions, protected Mesh
{
    Q_OBJECT

public:
    explicit QScopWidget(QWidget *parent = nullptr, std::string filePath = "");
    ~QScopWidget() override;

protected:
    void initializeGL() override;
    void resizeGL(int w, int h) override;
    void paintGL() override;
    void keyPressEvent(QKeyEvent *event) override;
    void mousePressEvent(QMouseEvent *event) override;
    void mouseMoveEvent(QMouseEvent *event) override;
    void wheelEvent(QWheelEvent *event) override;

private:
    void loadTexture(const QString &imagePath);

    GLuint _vao = 0;
    GLuint _vbo = 0;
    GLuint _ebo = 0;
    GLuint _texture = 0;

	GLuint _shaderProgram = 0;
	GLuint _uMVPLoc = -1;
    GLint  _uTextureMixLoc = -1;

	float _angleY = 0.0f;
    float _angleX = 0.0f;
    float _x = 0.0f;
    float _y = 0.0f;
    float _z = -3.5f;
    bool _rotation = false;
    bool _controls = false;
    float _textureMix = 0.0f;// 0 a 1 transizione texture
    float _targetTextureMix = 0.0f; // se voglio andare da 0 a 1 e viceversa
	
    QPoint _lastMousePos;
    QTimer* _timer = nullptr;
};