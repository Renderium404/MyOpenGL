#include "Renderer.h"
#include "ShaderComposer.h"
#include <QFileInfo>
#include <QDebug>
#include <utility>

Renderer::Renderer(QString shaderDirectory)
    : m_shaderDirectory(std::move(shaderDirectory)) {}

bool Renderer::initialize()
{
    m_device.reset(new GraphicsDevice);
    m_initialized = m_device->initialize();
    if (!m_initialized) m_device.reset();
    m_dirty = true;
    return m_initialized;
}

void Renderer::release()
{
    m_program.release();
    if (m_initialized) m_device->release();
    m_device.reset();
    m_initialized = false;
    m_dirty = true;
}

bool Renderer::attachShader(const QString& path)
{
    const QFileInfo info(path);
    if (!info.isFile() || info.suffix() != "glsl" ||
        m_modules.contains(path)) {
        qWarning() << "Invalid or already attached shader module:" << path;
        return false;
    }
    m_modules.append(path);
    m_dirty = true;
    return true;
}

bool Renderer::detachShader(const QString& path)
{
    if (!m_modules.removeOne(path)) {
        qWarning() << "Shader module not attached:" << path;
        return false;
    }
    m_dirty = true;
    return true;
}

void Renderer::render()
{
    if (!m_initialized) {
        qWarning() << "Renderer is not initialized";
        return;
    }
    m_device->clear();
    if (m_dirty) {
        m_dirty = false;
        m_program.release();
        QByteArray vertex, fragment;
        if (!ShaderComposer::compose(m_shaderDirectory, m_modules, vertex, fragment) ||
            !m_program.build(vertex, fragment)) return;
        qInfo() << "Shader program built. Modules:" << m_modules;
    }
    if (!m_program.isReady()) return; // Failed build was logged; leave background only.
    if (!m_program.bind()) return;
    m_device->drawTriangle();
    m_program.unbind();
}
