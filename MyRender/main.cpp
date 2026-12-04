#include <QApplication>
#include <QSurfaceFormat>
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QPushButton>
#include <QListWidget>
#include <QFileDialog>
#include <QFileInfo>
#include <QDir>
#include <QLabel>
#include <initializer_list>
#include "Widget/RenderWidget.h"

int main(int argc, char** argv)
{
    // Require desktop OpenGL rather than ANGLE/OpenGL ES.
    QApplication::setAttribute(Qt::AA_UseDesktopOpenGL);

    QSurfaceFormat format;
    format.setRenderableType(QSurfaceFormat::OpenGL);
    format.setVersion(3, 3);
    format.setProfile(QSurfaceFormat::CoreProfile);
    QSurfaceFormat::setDefaultFormat(format);
    QApplication app(argc, argv);
    const QString shaders = QDir(app.applicationDirPath()).filePath("Shaders");

    QWidget window;
    window.setWindowTitle("MyRender - Dynamic Shader Modules");
    auto* layout = new QHBoxLayout(&window);
    auto* view = new RenderWidget(shaders, &window);
    layout->addWidget(view, 1);
    auto* controls = new QVBoxLayout;
    layout->addLayout(controls);
    auto* list = new QListWidget(&window);
    list->setMinimumWidth(210);
    controls->addWidget(new QLabel("Attached modules (execution order)"));
    controls->addWidget(list);
    const auto attach = [view, list](const QString& path) {
        const QString absolute = QFileInfo(path).absoluteFilePath();
        if (!view->attachShader(absolute)) return;
        auto* item = new QListWidgetItem(QFileInfo(absolute).completeBaseName(), list);
        item->setData(Qt::UserRole, absolute);
        item->setToolTip(absolute);
    };
    for (const QString& name : {QString("Grayscale"), QString("Highlight"), QString("Invert")}) {
        auto* button = new QPushButton("Attach " + name, &window);
        controls->addWidget(button);
        QObject::connect(button, &QPushButton::clicked, &window, [=] {
            attach(QDir(shaders).filePath("Modules/" + name + ".glsl"));
        });
    }
    auto* external = new QPushButton("Attach external GLSL...", &window);
    controls->addWidget(external);
    QObject::connect(external, &QPushButton::clicked, &window, [&window, attach, shaders] {
        const QString path = QFileDialog::getOpenFileName(&window, "Attach module", shaders, "GLSL (*.glsl)");
        if (!path.isEmpty()) attach(path);
    });
    auto* detach = new QPushButton("Detach selected", &window);
    controls->addWidget(detach);
    QObject::connect(detach, &QPushButton::clicked, &window, [=] {
        auto* item = list->currentItem();
        if (item && view->detachShader(item->data(Qt::UserRole).toString())) delete item;
    });
    auto* reload = new QPushButton("Reload shader files", &window);
    controls->addWidget(reload);
    QObject::connect(reload, &QPushButton::clicked, view, &RenderWidget::reloadShaders);
    controls->addWidget(new QLabel("Build errors: application debug output"));
    window.resize(850, 500);
    window.show();
    return app.exec();
}
