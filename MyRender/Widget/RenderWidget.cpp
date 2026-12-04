#include "RenderWidget.h"
#include <QOpenGLContext>
#include <QDebug>

RenderWidget::RenderWidget(const QString& shaderDirectory, QWidget* parent)
    : QOpenGLWidget(parent), m_renderer(shaderDirectory) {}

RenderWidget::~RenderWidget()
{
    cleanupGL();
}

void RenderWidget::initializeGL()
{
    m_cleanupConnection = connect(context(), &QOpenGLContext::aboutToBeDestroyed,
                                  this, &RenderWidget::cleanupGL, Qt::DirectConnection);
    m_ready = m_renderer.initialize();
    if (!m_ready) qWarning() << "RenderWidget initialization failed";
}

void RenderWidget::cleanupGL()
{
    disconnect(m_cleanupConnection);
    if (!m_ready) return;
    makeCurrent();
    if (QOpenGLContext::currentContext() != context()) {
        qFatal("Cannot make RenderWidget context current during cleanup");
    }
    m_renderer.release();
    doneCurrent();
    m_ready = false;
}

void RenderWidget::paintGL()
{
    if (m_ready) m_renderer.render();
}

bool RenderWidget::attachShader(const QString& path)
{
    if (!m_renderer.attachShader(path)) return false;
    update();
    return true;
}

bool RenderWidget::detachShader(const QString& path)
{
    if (!m_renderer.detachShader(path)) return false;
    update();
    return true;
}

void RenderWidget::reloadShaders()
{
    m_renderer.reloadShaders();
    update();
}
