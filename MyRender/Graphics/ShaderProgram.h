#pragma once
#include <QOpenGLShaderProgram>
#include <memory>

class ShaderProgram
{
public:
    bool build(const QByteArray& vertex, const QByteArray& fragment);
    bool bind();
    void unbind();
    void release();
    bool isReady() const { return bool(m_program); }
private:
    std::unique_ptr<QOpenGLShaderProgram> m_program;
};
