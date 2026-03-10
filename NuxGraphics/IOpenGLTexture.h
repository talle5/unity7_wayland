#pragma once

#include <epoxy/gl.h>
#include <memory>
#include <vector>

namespace nux
{
class IOpenGLBaseTexture
{
    public:
    IOpenGLBaseTexture(unsigned int Width, unsigned int Height, GLenum Format)
        : _Width(Width), _Height(Height), _PixelFormat(Format)
    { glGenTextures(1, &_TextureID); }

    virtual ~IOpenGLBaseTexture() { glDeleteTextures(1, &_TextureID); }


    int GetWidth() const { return _Width; }
    int GetHeight() const { return _Height; }
    int GetDepth() const { return 1; }
    GLuint GetID() const { return _TextureID; }

    void BindTexture(int Unit = 0)
    {
        glActiveTexture(GL_TEXTURE0 + Unit);
        glBindTexture(GL_TEXTURE_2D, _TextureID);
    }


    void SetFiltering(unsigned int MIN, unsigned int MAG) {}
    void SetWrap(unsigned int U, unsigned int V) {}

    protected:
    GLuint _TextureID;
    int _Width, _Height;
    GLenum _PixelFormat;
};

class IOpenGLTexture2D : public IOpenGLBaseTexture
{
    public:
    IOpenGLTexture2D(int width, int height, GLenum format)
        : IOpenGLBaseTexture(width, height, format)
    {
        glBindTexture(GL_TEXTURE_2D, _TextureID);
        glTexImage2D(GL_TEXTURE_2D, 0, format, width, height, 0, format, GL_UNSIGNED_BYTE,
                     nullptr);

        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    }

    void Update(void *data, int width, int height, GLenum format)
    {
        glBindTexture(GL_TEXTURE_2D, _TextureID);
        glTexSubImage2D(GL_TEXTURE_2D, 0, 0, 0, width, height, format, GL_UNSIGNED_BYTE, data);
    }
};
}
