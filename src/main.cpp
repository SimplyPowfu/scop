#include <iostream>
#include <QApplication>
#include "QWidget.hpp"
#include "Matrix4.hpp"

int main(int argc, char **argv)
{
    QApplication app(argc, argv);

    QSurfaceFormat format;
    format.setDepthBufferSize(24);
    format.setStencilBufferSize(8);
    format.setVersion(4, 6);
    format.setProfile(QSurfaceFormat::CoreProfile);
    QSurfaceFormat::setDefaultFormat(format);

    QScopWidget widget;
    widget.setWindowTitle("Scop");
    widget.resize(720, 500);
    widget.show();

    try
    {
        Matrix4 matrix;
        std::cout << matrix << std::endl;
    } catch (const std::exception &e) {
        std::cerr << e.what() << std::endl;
        return 1;
    }
    return app.exec();
}