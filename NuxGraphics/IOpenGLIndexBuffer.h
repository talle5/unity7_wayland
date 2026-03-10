

#ifndef IOPENGLINDEXBUFFER_H
#define IOPENGLINDEXBUFFER_H

#include <epoxy/gl.h>
#include <epoxy/gl.h>
namespace nux
{
class IOpenGLIndexBuffer {
    public:
        IOpenGLIndexBuffer(int size) {
            glGenBuffers(1, &_ibo);
            glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, _ibo);
            glBufferData(GL_ELEMENT_ARRAY_BUFFER, size, nullptr, GL_STATIC_DRAW);
        }
        ~IOpenGLIndexBuffer() { glDeleteBuffers(1, &_ibo); }
        GLuint GetID() const { return _ibo; }
    private:
        GLuint _ibo;
    };


}

#endif
