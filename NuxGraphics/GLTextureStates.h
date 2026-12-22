

#ifndef GLURESTATES_H
#define GLURESTATES_H

#include <epoxy/gl.h>

namespace nux
{
class GpuDevice;
class GLTextureStates
{
    public:
    GLTextureStates(GLuint Type = GL_TEXTURE_2D);
    ~GLTextureStates();

    void ResetDefault();
    void ResetStateChangeToDefault();
    void SetRenderStates();

    void SetType(GLuint Type);

    void SetFiltering(
      unsigned int MIN = GL_NEAREST,
      unsigned int MAG = GL_NEAREST);

    void SetWrap(unsigned int U = GL_REPEAT, unsigned int V = GL_REPEAT,
                 unsigned int W = GL_REPEAT);

    void SetLOD(float MinLod = -1000.0f, float MaxLod = +1000.0f);

    void SetMipLevel(unsigned int MinMip = 0, unsigned int MaxMip = 1000);

    void SetBorderColor(float R, float G, float B, float A);

    private:
    void HW_SetFiltering();
    void HW_SetWrap();
    void HW_SetLOD();
    void HW_SetMipLevel();
    void HW_SetBorderColor();

    int m_Type;

    friend class GpuDevice;
};






































































































}

#endif
