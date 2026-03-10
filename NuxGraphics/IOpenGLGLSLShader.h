

#ifndef IOPENGLSHADER_H
#define IOPENGLSHADER_H

#include "GLShaderParameter.h"
#include <epoxy/gl.h>
namespace nux
{

class IOpenGLResource;
bool ExtractShaderString3(const std::string &ShaderToken, const std::string &ShaderSource,
                          std::string &RetSource,
                          std::string ShaderPreprocessorDefines = "");

class IOpenGLShader
{
    IOpenGLShader(std::string ShaderName, IOpenGLResource ResourceType);
    virtual ~IOpenGLShader();

    public:
    virtual void SetShaderCode(const char *ShaderCode, const char *ShaderPreprocessorDefines = "")
        = 0;
    virtual bool Compile() = 0;
    virtual bool IsValid() = 0;
    std::string _ShaderName;
    std::string _ShaderCode;
};

class IOpenGLVertexShader : public IOpenGLShader
{

    public:
    virtual ~IOpenGLVertexShader();
    virtual void SetShaderCode(const char *ShaderCode,
                               const char *VtxShaderPreprocessorDefines = "");
    virtual bool Compile();
    virtual bool IsValid();

    private:
    IOpenGLVertexShader(std::string ShaderName = "Vertex Shader");
    int m_CompiledAndReady;
    friend class GpuDevice;
};

class IOpenGLPixelShader : public IOpenGLShader
{

    public:
    virtual ~IOpenGLPixelShader();
    virtual void SetShaderCode(const char *ShaderCode,
                               const char *FrgShaderPreprocessorDefines = "");
    virtual bool Compile();
    virtual bool IsValid();

    private:
    IOpenGLPixelShader(std::string ShaderName = "Fragment Shader");
    int m_CompiledAndReady;
    friend class GpuDevice;
};

class IOpenGLShaderProgram
{

    public:
    virtual ~IOpenGLShaderProgram();


    void LoadVertexShader(const char *glslshader, const char *VtxShaderPreprocessorDefines = "");
    void LoadPixelShader(const char *glslshader, const char *FrgShaderPreprocessorDefines = "");
    void LoadIShaderFile(const char *ShaderFileName, const char *VtxShaderPreprocessorDefines = "",
                         const char *FrgShaderPreprocessorDefines = "");
    void LoadIShader(const char *ShaderCode, const char *VtxShaderPreprocessorDefines = "",
                     const char *FrgShaderPreprocessorDefines = "");
    void AddShaderParameter(GLShaderParameter *Parameter);
    void AddShaderObject(std::shared_ptr<IOpenGLShader> ShaderObject);
    void RemoveShaderObject(std::shared_ptr<IOpenGLShader> ShaderObject);
    void ClearShaderObjects();
    bool Link();

    static void SetShaderTracking(bool enabled);

    public:
    bool SetUniform1f(char *varname, float v0);
    bool SetUniform2f(char *varname, GLfloat v0, GLfloat v1);
    bool SetUniform3f(char *varname, GLfloat v0, GLfloat v1, GLfloat v2);
    bool SetUniform4f(char *varname, GLfloat v0, GLfloat v1, GLfloat v2, GLfloat v3);

    bool SetUniform1i(char *varname, GLint v0);
    bool SetUniform2i(char *varname, GLint v0, GLint v1);
    bool SetUniform3i(char *varname, GLint v0, GLint v1, GLint v2);
    bool SetUniform4i(char *varname, GLint v0, GLint v1, GLint v2, GLint v3);

    bool SetUniform1fv(char *varname, GLsizei count, GLfloat *value);
    bool SetUniform2fv(char *varname, GLsizei count, GLfloat *value);
    bool SetUniform3fv(char *varname, GLsizei count, GLfloat *value);
    bool SetUniform4fv(char *varname, GLsizei count, GLfloat *value);

    bool SetUniform1iv(char *varname, GLsizei count, GLint *value);
    bool SetUniform2iv(char *varname, GLsizei count, GLint *value);
    bool SetUniform3iv(char *varname, GLsizei count, GLint *value);
    bool SetUniform4iv(char *varname, GLsizei count, GLint *value);

    bool SetUniformMatrix2fv(char *varname, GLsizei count, GLboolean transpose, GLfloat *value);
    bool SetUniformMatrix3fv(char *varname, GLsizei count, GLboolean transpose, GLfloat *value);
    bool SetUniformMatrix4fv(char *varname, GLsizei count, GLboolean transpose, GLfloat *value);

    bool SetUniform1f(GLint loc, GLfloat v0);
    bool SetUniform2f(GLint loc, GLfloat v0, GLfloat v1);
    bool SetUniform3f(GLint loc, GLfloat v0, GLfloat v1, GLfloat v2);
    bool SetUniform4f(GLint loc, GLfloat v0, GLfloat v1, GLfloat v2, GLfloat v3);

    bool SetUniform1i(GLint loc, GLint v0);
    bool SetUniform2i(GLint loc, GLint v0, GLint v1);
    bool SetUniform3i(GLint loc, GLint v0, GLint v1, GLint v2);
    bool SetUniform4i(GLint loc, GLint v0, GLint v1, GLint v2, GLint v3);

    bool SetUniform1fv(GLint loc, GLsizei count, GLfloat *value);
    bool SetUniform2fv(GLint loc, GLsizei count, GLfloat *value);
    bool SetUniform3fv(GLint loc, GLsizei count, GLfloat *value);
    bool SetUniform4fv(GLint loc, GLsizei count, GLfloat *value);

    bool SetUniform1iv(GLint loc, GLsizei count, GLint *value);
    bool SetUniform2iv(GLint loc, GLsizei count, GLint *value);
    bool SetUniform3iv(GLint loc, GLsizei count, GLint *value);
    bool SetUniform4iv(GLint loc, GLsizei count, GLint *value);

    bool SetUniformLocMatrix2fv(GLint loc, GLsizei count, GLboolean transpose, GLfloat *value);
    bool SetUniformLocMatrix3fv(GLint loc, GLsizei count, GLboolean transpose, GLfloat *value);
    bool SetUniformLocMatrix4fv(GLint loc, GLsizei count, GLboolean transpose, GLfloat *value);

    void GetUniformfv(char *name, GLfloat *values);
    void GetUniformiv(char *name, GLint *values);
    int GetUniformLocation(const GLchar *name);
    void GetActiveUniform(GLuint index, GLsizei maxLength, GLsizei *length, GLint *size,
                          GLenum *type, GLchar *name);
























    void GetObjectParameterfv(GLenum pname, GLfloat *params);
    bool SetSampler(char *name, int exture_unit);

    GLShaderParameter *_FirstParameter;
    void CheckAttributeLocation();
    void CheckUniformLocation();
    int GetAttributeLocation(const char *AttributeName);

    private:
    IOpenGLShaderProgram(std::string ShaderProgramName = std::string("ShaderProgram"));
    ShaderAttributeDefinition
        m_ProgramAttributeDefinition[16 ];
    std::vector<std::shared_ptr<IOpenGLShader> > ShaderObjectList;
    bool m_CompiledAndReady;
    std::string _ShaderProgramName;
    friend class GpuDevice;
};

}

#endif
