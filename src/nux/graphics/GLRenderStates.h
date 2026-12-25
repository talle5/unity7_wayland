#ifndef GLRENDERSTATES_H
#define GLRENDERSTATES_H

#include <epoxy/gl.h>

namespace nux {
class GLRenderStates {
public:
    GLRenderStates() {}

    void SetBlend(bool enable, GLenum src = GL_SRC_ALPHA, GLenum dst = GL_ONE_MINUS_SRC_ALPHA) {
        if (enable) {
            glEnable(GL_BLEND);
            glBlendFunc(src, dst);
        } else {
            glDisable(GL_BLEND);
        }
    }
};
}  // namespace nux
#endif