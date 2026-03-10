

#ifndef IOPENGLVERTEXDECLARATION_H
#define IOPENGLVERTEXDECLARATION_H


#include <epoxy/gl.h>


namespace nux
{
class IOpenGLVertexDeclaration
{
    public:
    IOpenGLVertexDeclaration() { glGenVertexArrays(1, &_vao); }
    ~IOpenGLVertexDeclaration() { glDeleteVertexArrays(1, &_vao); }
    void Bind() { glBindVertexArray(_vao); }

    private:
    GLuint _vao;
};

}

#endif
