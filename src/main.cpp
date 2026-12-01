#include <iostream>
#include <QApplication>
#include "QWidget.hpp"
#include "Matrix4.hpp"

int main(int argc, char **argv)
{
    if (argc != 2)
    {
        std::cout << "Invalid Paramenter: [./scop <.obj>]";
        return 1;
    }
    
    QSurfaceFormat format;
    format.setDepthBufferSize(24);
    format.setStencilBufferSize(8);
    format.setVersion(4, 6);
    format.setProfile(QSurfaceFormat::CoreProfile);
    QSurfaceFormat::setDefaultFormat(format);
    QApplication app(argc, argv);

    try
    {
        QScopWidget widget(nullptr, argv[1]);
        widget.setWindowTitle("Scop");
        widget.resize(720, 500);
        widget.show();
        if (!widget.context() || !widget.context()->isValid())
            throw std::runtime_error("Failed to create OpenGL context");
        std::cout << "\nPress E to See/Hide controls" << std::endl;
        return app.exec();
    } catch (const std::exception &e) {
        std::cerr << e.what() << std::endl;
        return 1;
    }
}