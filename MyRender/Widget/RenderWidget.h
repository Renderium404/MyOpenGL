#pragma once
#include <QOpenGLWidget>
#include <QMetaObject>
#include "Renderer/Renderer.h"

class RenderWidget : public QOpenGLWidget
{
public:
    explicit RenderWidget(const QString& shaderDirectory, QWidget* parent = nullptr);
    ~RenderWidget() override;
    bool attachShader(const QString& path);
    bool detachShader(const QString& path);
    void reloadShaders();
protected:
    void initializeGL() override;
    void paintGL() override;
private:
    void cleanupGL();
    Renderer m_renderer;
    QMetaObject::Connection m_cleanupConnection;
    bool m_ready = false;
};
