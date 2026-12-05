#pragma once
#include <QOpenGLFunctions_3_3_Core>

class GraphicsDevice : protected QOpenGLFunctions_3_3_Core
{
public:
    bool initialize();
    void clear();
    void drawTriangle();
    void release();
private:
    GLuint m_vao = 0;
    GLuint m_vbo = 0;
};
