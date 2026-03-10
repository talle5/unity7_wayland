#ifndef GLSHADERPARAMETER_H
#define GLSHADERPARAMETER_H

#include <epoxy/gl.h>
namespace nux
{
class GLShaderParameter
{
    public:
    GLShaderParameter(int location = -1) : m_location(location) {}
    int GetLocation() const { return m_location; }

    private:
    int m_location;
};

}

#endif
