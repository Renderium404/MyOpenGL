#pragma once
#include "Graphics/GraphicsDevice.h"
#include "Graphics/ShaderProgram.h"
#include <QStringList>
#include <memory>

class Renderer
{
public:
    explicit Renderer(QString shaderDirectory);
    bool initialize();
    void release();
    bool attachShader(const QString& path);
    bool detachShader(const QString& path);
    void reloadShaders() { m_dirty = true; }
    void render();
private:
    std::unique_ptr<GraphicsDevice> m_device;
    ShaderProgram m_program;
    QString m_shaderDirectory;
    QStringList m_modules;
    bool m_dirty = true;
    bool m_initialized = false;
};
