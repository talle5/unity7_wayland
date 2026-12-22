#ifndef GLRENDERSTATES_H
#define GLRENDERSTATES_H

#include <epoxy/gl.h>

namespace nux
{
class GLRenderStates
{
    public:
    GLRenderStates() {}


    void SetBlend(bool enable, GLenum src = GL_SRC_ALPHA, GLenum dst = GL_ONE_MINUS_SRC_ALPHA)
    {
        if (enable) {
            glEnable(GL_BLEND);
            glBlendFunc(src, dst);
        } else {
            glDisable(GL_BLEND);
        }
    }

    void EnableBlend(bool enable, GLenum src = GL_SRC_ALPHA, GLenum dst = GL_ONE_MINUS_SRC_ALPHA)
    {
        SetBlend(enable, src, dst);
    }

    void SetDepthTest(bool enable)
    {
        if (enable)
            glEnable(GL_DEPTH_TEST);
        else
            glDisable(GL_DEPTH_TEST);
    }

    void SetColorMask(bool r, bool g, bool b, bool a) { glColorMask(r, g, b, a); }

    void Apply() {}
};
}
#endif