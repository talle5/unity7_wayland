#pragma once

#include <epoxy/gl.h>
namespace nux
{
class ImageSurface
{
    private:
    int m_width, m_height;
    GLenum m_format;

    public:
    ImageSurface() : m_width(0), m_height(0), m_format(GL_RGBA) {}


    int GetWidth() const { return m_width; }
    int GetHeight() const { return m_height; }
    GLenum GetFormat() const { return m_format; }






};
}