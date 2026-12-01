#include "QWidget.hpp"
#include "pipelineShader.hpp"
#include "Matrix4.hpp"

QScopWidget::QScopWidget(QWidget *parent, std::string filePath) : QOpenGLWidget(parent), Mesh(filePath)
{
	setFocusPolicy(Qt::StrongFocus);
	_timer = new QTimer(this);
	connect(_timer, &QTimer::timeout, this, [this]() {
		if (_rotation)
			_angleY += 0.02f;
		if (_textureMix < _targetTextureMix)
            _textureMix = std::min(_targetTextureMix, _textureMix + 0.03f);
        else if (_textureMix > _targetTextureMix)
            _textureMix = std::max(_targetTextureMix, _textureMix - 0.03f);
        update();
    });
	_timer->start(16);
}

void QScopWidget::loadTexture(const QString &imagePath)
{
    QImage img(imagePath);
    if (img.isNull())
		throw std::invalid_argument("Attenzione: impossibile caricare la texture" + imagePath.toStdString());

    // Convert RGBA a 32 bit compatibile con OpenGL
    if (img.isNull())
        throw std::invalid_argument("Immagine di input non valida");

    QImage glImg = img.convertToFormat(QImage::Format_RGBA8888).mirrored(false, true);
    
    if (glImg.isNull())
        throw std::runtime_error("Errore: impossibile convertire l'immagine in RGBA8888");
    glGenTextures(1, &_texture);
    glBindTexture(GL_TEXTURE_2D, _texture);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, glImg.width(), glImg.height(), 0, GL_RGBA, GL_UNSIGNED_BYTE, glImg.bits());
    glGenerateMipmap(GL_TEXTURE_2D);

    glBindTexture(GL_TEXTURE_2D, 0);
}

void QScopWidget::initializeGL()
{
	initializeOpenGLFunctions();
	glClearColor(0.8f, 0.8f, 0.8f, 1.0f);
	glEnable(GL_DEPTH_TEST);

	glGenVertexArrays(1, &_vao);
	glBindVertexArray(_vao);
	
	glGenBuffers(1, &_vbo);
	glBindBuffer(GL_ARRAY_BUFFER, _vbo);
	glBufferData(GL_ARRAY_BUFFER, _vertices.size() * sizeof(Vertex), _vertices.data(), GL_STATIC_DRAW);

	glGenBuffers(1, &_ebo);
	glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, _ebo);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, _indices.size() * sizeof(unsigned int), _indices.data(), GL_STATIC_DRAW);

    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, position));

    glEnableVertexAttribArray(1);
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, color));

	glEnableVertexAttribArray(2);
    glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, texCoords));

	glBindVertexArray(0);

	Shader shader;

	_shaderProgram = shader.createShaderProgram("shaders/vertex.glsl", "shaders/fragment.glsl", this);

	_uMVPLoc =  glGetUniformLocation(_shaderProgram, "u_MVP");
	if (_uMVPLoc == -1)
		throw std::invalid_argument("_uMVPLoc non trovato");
	_uTextureMixLoc = glGetUniformLocation(_shaderProgram, "u_TextureMix");

    loadTexture("resources/brickwall.bmp");
}

void QScopWidget::resizeGL(int w, int h)
{
	glViewport(0, 0, w, h);
}

void QScopWidget::paintGL()
{
    glEnable(GL_DEPTH_TEST);
    glDepthFunc(GL_LESS);
    glDepthMask(GL_TRUE);
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
	if (_shaderProgram == 0 || _indices.empty())
        throw std::invalid_argument("shaderProgram o indices invalidi");

	glUseProgram(_shaderProgram);

    float aspect = (float)width() / (float)(height() > 0 ? height() : 1);
    float fov_rad = 45.0f * (3.1415926535f / 180.0f);

    Matrix4 proj = Matrix4::perspective(fov_rad, aspect, 0.1f, 100.0f);
	Matrix4 view = Matrix4::translation(_x, _y, _z);
	Matrix4 model = Matrix4::rotationX(_angleX) * Matrix4::rotationY(_angleY);
	Matrix4 mvp = proj * view * model;

	if (_uMVPLoc != -1)
        glUniformMatrix4fv(_uMVPLoc, 1, GL_FALSE, mvp.data());
	if (_uTextureMixLoc != -1)
        glUniform1f(_uTextureMixLoc, _textureMix);
	
	glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, _texture);
	
	glBindVertexArray(_vao);
	glDrawElements(GL_TRIANGLES, static_cast<GLsizei>(_indices.size()), GL_UNSIGNED_INT, nullptr);
	
    glBindVertexArray(0);
	glUseProgram(0);
    
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing);
    painter.setRenderHint(QPainter::TextAntialiasing);

    if (_controls)
    {
        QRect hudRect(12, 12, 230, 180);
        painter.setBrush(QColor(20, 20, 20, 160));
        painter.drawRoundedRect(hudRect, 6, 6);

        // Titolo
        QFont font = painter.font();
        font.setPointSize(10);
        font.setBold(true);
        painter.setFont(font);
        painter.setPen(QColor(0, 210, 255));
        painter.drawText(85, 34, "CONTROLLI");

        // Linea divisoria
        painter.setPen(QColor(255, 255, 255, 40));
        painter.drawLine(24, 42, 230, 42);

        // Testi dei comandi
        font.setBold(false);
        font.setPointSize(9);
        painter.setFont(font);
        painter.setPen(Qt::white);

        int startY = 50;
        int lineSpacing = 20;

        painter.drawText(24, startY + lineSpacing * 1, "Left Mouse Drag : Ruota Modello");
        painter.drawText(24, startY + lineSpacing * 2, "Right Mouse Drag : Sposta Modello");
        painter.drawText(24, startY + lineSpacing * 3, "Rotellina : Zoom In / Out");
        painter.drawText(24, startY + lineSpacing * 4, "Spazio : Auto-Rotazione On/Off");
        painter.drawText(24, startY + lineSpacing * 5, "T : Transizione Texture");
        painter.drawText(24, startY + lineSpacing * 6, "R : Reset Posizione");
    }
    else
    {
        QRect btnRect(12, 12, 32, 32);
        painter.setBrush(QColor(20, 20, 20, 180));
        painter.setPen(QColor(255, 255, 255, 40));
        painter.drawRoundedRect(btnRect, 6, 6);

        painter.setPen(QPen(Qt::white, 2, Qt::SolidLine, Qt::RoundCap));
        painter.drawLine(19, 20, 37, 20);
        painter.drawLine(19, 27, 37, 27);
        painter.drawLine(19, 34, 37, 34);
    }
    painter.end();
}

void QScopWidget::keyPressEvent(QKeyEvent *event)
{
    if (event->key() == Qt::Key_T)
        _targetTextureMix = (_targetTextureMix == 0.0f) ? 1.0f : 0.0f;
	else if (event->key() == Qt::Key_Space)
		_rotation = !_rotation;
	else if (event->key() == Qt::Key_E)
		_controls = !_controls;
	else if (event->key() == Qt::Key_R)
	{
		_x = 0.0f;
		_y = 0.0f;
		_z = -3.5f;
		_angleY = 0.0f;
		_angleX = 0.0f;
	}
    QOpenGLWidget::keyPressEvent(event);
}

void QScopWidget::mousePressEvent(QMouseEvent *event)
{
    if (event->button() == Qt::LeftButton)
        _lastMousePos = event->pos();
	else if (event->button() == Qt::RightButton)
        _lastMousePos = event->pos();
    QOpenGLWidget::mousePressEvent(event);
}

void QScopWidget::mouseMoveEvent(QMouseEvent *event)
{
    if (event->buttons() & Qt::LeftButton)
    {
        float dx = static_cast<float>(event->position().x() - _lastMousePos.x());
        float dy = static_cast<float>(event->position().y() - _lastMousePos.y());

        const float sensitivity = 0.005f;

        _angleY += dx * sensitivity;
        _angleX += dy * sensitivity;
    }
	else if (event->buttons() & Qt::RightButton)
	{
		float dx = static_cast<float>(event->position().x() - _lastMousePos.x());
        float dy = static_cast<float>(event->position().y() - _lastMousePos.y());

        const float sensitivity = 0.005f;
		
		_x += dx * sensitivity;
        _y -= dy * sensitivity;
	}
	_lastMousePos = event->pos();
    QOpenGLWidget::mouseMoveEvent(event);
}

void QScopWidget::wheelEvent(QWheelEvent *event)
{
    int numDegrees = event->angleDelta().y() / 8;
    int numSteps = numDegrees / 15;

    const float zoomSpeed = 0.2f;
    _z += numSteps * zoomSpeed;

    if (_z > -0.5f)
        _z = -0.5f;
    if (_z < -20.0f)
        _z = -20.0f;
    event->accept();
}

QScopWidget::~QScopWidget()
{
	makeCurrent();
    if (_vao) glDeleteVertexArrays(1, &_vao);
    if (_vbo) glDeleteBuffers(1, &_vbo);
    if (_ebo) glDeleteBuffers(1, &_ebo);
	if (_texture) glDeleteTextures(1, &_texture);
    if (_shaderProgram) glDeleteProgram(_shaderProgram);
    doneCurrent();
}