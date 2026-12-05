#include <QApplication>
#include <QSurfaceFormat>
#include <QDir>
#include <QDebug>

#include "MyRenderSandboxWidget.h"

int main(int argc, char* argv[])
{
    QApplication::setAttribute(Qt::AA_UseDesktopOpenGL);

    QSurfaceFormat format;
    format.setRenderableType(QSurfaceFormat::OpenGL);
    format.setVersion(3, 3);
    format.setProfile(QSurfaceFormat::CoreProfile);
    format.setDepthBufferSize(24);
    QSurfaceFormat::setDefaultFormat(format);

    QApplication app(argc, argv);

    const QString shaderDirectory = QString::fromUtf8(MYRENDER_SHADER_DIR);
    if (!QDir(shaderDirectory).exists())
    {
        qWarning() << "Shader directory does not exist:" << shaderDirectory;
        return 1;
    }

    MyRenderSandboxWidget widget(shaderDirectory);
    widget.resize(1000, 600);
    widget.show();

    return app.exec();
}
