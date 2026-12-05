#include "ShaderProgram.h"
#include <QDebug>
#include <utility>

bool ShaderProgram::build(const QByteArray& vertex, const QByteArray& fragment)
{
    release(); // Do not silently keep using an old program on failure.
    std::unique_ptr<QOpenGLShaderProgram> program(new QOpenGLShaderProgram);
    if (!program->addShaderFromSourceCode(QOpenGLShader::Vertex, vertex)) {
        qWarning().noquote() << "Vertex compile failed:" << program->log() << '\n' << vertex;
        return false;
    }
    if (!program->addShaderFromSourceCode(QOpenGLShader::Fragment, fragment)) {
        qWarning().noquote() << "Fragment compile failed:" << program->log() << '\n' << fragment;
        return false;
    }
    if (!program->link()) {
        qWarning().noquote() << "Shader link failed:" << program->log();
        return false;
    }
    m_program = std::move(program);
    return true;
}

bool ShaderProgram::bind()
{
    if (!m_program || !m_program->bind()) {
        qWarning() << "Shader program bind failed";
        return false;
    }
    return true;
}
void ShaderProgram::unbind() { m_program->release(); }
void ShaderProgram::release() { m_program.reset(); }
