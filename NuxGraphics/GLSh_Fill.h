

#ifndef GLSH_FILL_H
#define GLSH_FILL_H

#include "../NuxCore/Math/Matrix4.h"
#include "GLShaderParameter.h"
#include "IOpenGLGLSLShader.h"
#include <memory>

namespace nux
{

class TemplateQuadBuffer;

class GLSh_Fill
{
    public:
    GLShaderParameter *RGB;
    GLShaderParameter *ViewProjectionMatrix;
    GLShaderParameter *Scale;
    GLShaderParameter *Offset;

    GLSh_Fill();
    ~GLSh_Fill();

    void CacheShader();
    void SetColor(float R, float G, float B, float A);
    void Render(int x, int y, int z, int width, int height);

    void SetTransformMatrix(const Matrix4 &TransformMatrix);

    private:
    float _R, _G, _B, _A;

    std::shared_ptr<IOpenGLVertexShader> vs;
    std::shared_ptr<IOpenGLPixelShader> ps;
    std::shared_ptr<IOpenGLShaderProgram> sprog;
    Matrix4 m_TransformMatrix;
    TemplateQuadBuffer *m_QuadBuffer;
};
}

#endif
