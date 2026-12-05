#include "GraphicsDevice.h"
#include <QDebug>
#include <QOpenGLContext>
#include <QSurfaceFormat>

bool GraphicsDevice::initialize()
{
    QOpenGLContext* context = QOpenGLContext::currentContext();
    if (!context || !context->isValid()) {
        qWarning() << "GraphicsDevice requires a valid current OpenGL context";
        return false;
    }

    const QSurfaceFormat actual = context->format();
    qInfo() << "Actual OpenGL context:"
            << actual.majorVersion() << actual.minorVersion()
            << "profile:" << actual.profile()
            << "OpenGL ES:" << context->isOpenGLES();

    if (context->isOpenGLES() ||
        (actual.majorVersion() < 3 ||
         (actual.majorVersion() == 3 && actual.minorVersion() < 3)) ||
        actual.profile() != QSurfaceFormat::CoreProfile) {
        qWarning() << "Desktop OpenGL 3.3 Core or later is required; no fallback";
        return false;
    }

    if (!initializeOpenGLFunctions()) {
        qWarning() << "OpenGL 3.3 Core functions unavailable";
        return false;
    }
    const GLfloat vertices[] = {
        -0.7f, -0.65f, 0.f,
         0.7f, -0.65f, 0.f,
         0.f,   0.7f,  0.f
    };
    glGenVertexArrays(1, &m_vao);
    glGenBuffers(1, &m_vbo);
    glBindVertexArray(m_vao);
    glBindBuffer(GL_ARRAY_BUFFER, m_vbo);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(GLfloat), nullptr);
    glEnableVertexAttribArray(0);
    glBindVertexArray(0);
    glBindBuffer(GL_ARRAY_BUFFER, 0);
    const GLenum error = glGetError();
    if (error != GL_NO_ERROR || !m_vao || !m_vbo) {
        qWarning() << "Triangle initialization failed, GL error:" << error;
        release();
        return false;
    }
    return true;
}

void GraphicsDevice::clear()
{
    glClearColor(0.08f, 0.09f, 0.11f, 1.f);
    glClear(GL_COLOR_BUFFER_BIT);
}

void GraphicsDevice::drawTriangle()
{
    glBindVertexArray(m_vao);
    glDrawArrays(GL_TRIANGLES, 0, 3);
    glBindVertexArray(0);
}

void GraphicsDevice::release()
{
    if (m_vbo) glDeleteBuffers(1, &m_vbo);
    if (m_vao) glDeleteVertexArrays(1, &m_vao);
    m_vao = m_vbo = 0;
}
