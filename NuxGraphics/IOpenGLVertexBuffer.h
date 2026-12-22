

#ifndef IOPENGLVERTEXBUFFER_H
#define IOPENGLVERTEXBUFFER_H

#include <epoxy/gl.h>
#include <epoxy/gl.h>
namespace nux
{

class IOpenGLVertexBuffer
{
    public:
    IOpenGLVertexBuffer(int size)
    {
        glGenBuffers(1, &_vbo);
        glBindBuffer(GL_ARRAY_BUFFER, _vbo);
        glBufferData(GL_ARRAY_BUFFER, size, nullptr, GL_DYNAMIC_DRAW);
    }
    ~IOpenGLVertexBuffer() { glDeleteBuffers(1, &_vbo); }
    GLuint GetID() const { return _vbo; }

    void *Lock() { return nullptr;  }
    void Unlock() {}

    private:
    GLuint _vbo;
};

}

#endif
