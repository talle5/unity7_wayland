#pragma once

#include <epoxy/gl.h>
#include <memory>
#include <string>

namespace nux
{

class IOpenGLBaseTexture
{
public:
    IOpenGLBaseTexture(unsigned int width, unsigned int height, GLenum format)
        : _Width(static_cast<int>(width)), _Height(static_cast<int>(height)), _PixelFormat(format)
    {
        glGenTextures(1, &_TextureID);
    }

    virtual ~IOpenGLBaseTexture()
    {
        if (_TextureID) {
            glDeleteTextures(1, &_TextureID);
            _TextureID = 0;
        }
    }

    IOpenGLBaseTexture(IOpenGLBaseTexture const &) = delete;
    IOpenGLBaseTexture &operator=(IOpenGLBaseTexture const &) = delete;

    [[nodiscard]] int GetWidth() const { return _Width; }
    [[nodiscard]] int GetHeight() const { return _Height; }
    [[nodiscard]] int GetDepth() const { return 1; }
    [[nodiscard]] GLuint GetID() const { return _TextureID; }

    void BindTexture(int unit = 0) const
    {
        glActiveTexture(GL_TEXTURE0 + unit);
        glBindTexture(GL_TEXTURE_2D, _TextureID);
    }

    void SetFiltering(GLenum min_filter, GLenum mag_filter)
    {
        glBindTexture(GL_TEXTURE_2D, _TextureID);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, static_cast<GLint>(min_filter));
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, static_cast<GLint>(mag_filter));
    }

    void SetWrap(GLenum wrap_s, GLenum wrap_t)
    {
        glBindTexture(GL_TEXTURE_2D, _TextureID);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, static_cast<GLint>(wrap_s));
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, static_cast<GLint>(wrap_t));
    }

protected:
    GLuint _TextureID = 0;
    int _Width = 0;
    int _Height = 0;
    GLenum _PixelFormat = GL_RGBA;
};

class IOpenGLTexture2D : public IOpenGLBaseTexture
{
public:
    IOpenGLTexture2D(int width, int height, GLenum format = GL_RGBA,
                     void const *data = nullptr)
        : IOpenGLBaseTexture(static_cast<unsigned int>(width),
                             static_cast<unsigned int>(height), format)
    {
        glBindTexture(GL_TEXTURE_2D, _TextureID);
        glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
        GLint internal_fmt = (format == GL_RED) ? GL_R8 : static_cast<GLint>(format);
        glTexImage2D(GL_TEXTURE_2D, 0, internal_fmt, width, height, 0, format,
                     GL_UNSIGNED_BYTE, data);

        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    }

    void Update(void const *data, int width, int height, GLenum format)
    {
        glBindTexture(GL_TEXTURE_2D, _TextureID);
        glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
        glTexSubImage2D(GL_TEXTURE_2D, 0, 0, 0, width, height, format, GL_UNSIGNED_BYTE, data);
    }

    static std::shared_ptr<IOpenGLTexture2D> CreateFromRGBA(int width, int height,
                                                            unsigned char const *pixels)
    {
        if (width <= 0 || height <= 0 || !pixels) {
            return nullptr;
        }
        return std::make_shared<IOpenGLTexture2D>(width, height, GL_RGBA, pixels);
    }

    static std::shared_ptr<IOpenGLTexture2D> LoadFromFile(std::string const &path,
                                                          int target_width = -1,
                                                          int target_height = -1);
};

} // namespace nux
