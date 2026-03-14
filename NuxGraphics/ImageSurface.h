#pragma once

#include <GL/gl.h>
namespace nux
{
class ImageSurface
{
    private:
    int m_width{0}, m_height{0};
    GLenum m_format{GL_RGBA};

    public:
    ImageSurface()  {}


    [[nodiscard]] int GetWidth() const { return m_width; }
    [[nodiscard]] int GetHeight() const { return m_height; }
    [[nodiscard]] GLenum GetFormat() const { return m_format; }






};
}