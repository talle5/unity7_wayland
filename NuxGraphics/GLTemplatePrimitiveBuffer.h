

#ifndef TEMPLATEPRIMITIVEBUFFER_H
#define TEMPLATEPRIMITIVEBUFFER_H

#include "../NuxCore/Math/Vector.h"
#include <epoxy/gl.h>

namespace nux
{
class TemplateQuadBuffer
{
    public:
    TemplateQuadBuffer(int NumQuads = 256)
    {
        m_NumQuad = NumQuads;

        glGenVertexArrays(1, &m_vao);
        glGenBuffers(1, &m_vbo);
    }

    ~TemplateQuadBuffer()
    {
        glDeleteVertexArrays(1, &m_vao);
        glDeleteBuffers(1, &m_vbo);
    }

    void SetPerVertexAttribute(unsigned int Index, int Num, Vec4 *pVector)
    {

        glBindBuffer(GL_ARRAY_BUFFER, m_vbo);
        glBufferData(GL_ARRAY_BUFFER, Num * sizeof(Vec4), pVector, GL_DYNAMIC_DRAW);
    }

    void Render(int NumPrimitives)
    {
        glBindVertexArray(m_vao);

        glDrawArrays(GL_TRIANGLES, 0, NumPrimitives * 3);
    }

    private:
    GLuint m_vao, m_vbo;
    int m_NumQuad;
};

}

#endif
