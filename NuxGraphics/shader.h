#ifndef UNITY_SHELL_WAYLAND_SHADER_H
#define UNITY_SHELL_WAYLAND_SHADER_H
#include <GLES3/gl3.h>
#include <iostream>
#include <string>

class Shader
{
public:
    // O ID do programa na Placa Gráfica
    GLuint ID;

    // Construtor vazio
    Shader() : ID(0) { }

    // Compila os shaders a partir de strings de texto
    void Compile(const char* vertexSource, const char* fragmentSource)
    {
        GLuint sVertex, sFragment;

        // Vertex Shader
        sVertex = glCreateShader(GL_VERTEX_SHADER);
        glShaderSource(sVertex, 1, &vertexSource, NULL);
        glCompileShader(sVertex);
        CheckCompileErrors(sVertex, "VERTEX");

        // Fragment Shader
        sFragment = glCreateShader(GL_FRAGMENT_SHADER);
        glShaderSource(sFragment, 1, &fragmentSource, NULL);
        glCompileShader(sFragment);
        CheckCompileErrors(sFragment, "FRAGMENT");

        // Shader Program (Junta os dois)
        this->ID = glCreateProgram();
        glAttachShader(this->ID, sVertex);
        glAttachShader(this->ID, sFragment);
        glLinkProgram(this->ID);
        CheckCompileErrors(this->ID, "PROGRAM");

        // Limpa a memória, os shaders já estão linkados no programa
        glDeleteShader(sVertex);
        glDeleteShader(sFragment);
    }

    // Liga este shader para ser usado no próximo desenho
    Shader& Use()
    {
        glUseProgram(this->ID);
        return *this;
    }

    // --- FUNÇÕES "CARTEIRO" (Enviam dados do C++ para o GLSL) ---
    void SetMatrix4(const char* name, const float* matrix)
    {
        glUniformMatrix4fv(glGetUniformLocation(this->ID, name), 1, GL_FALSE, matrix);
    }

    void SetVector4(const char* name, float x, float y, float z, float w)
    {
        glUniform4f(glGetUniformLocation(this->ID, name), x, y, z, w);
    }

    void SetInteger(const char* name, int value)
    {
        glUniform1i(glGetUniformLocation(this->ID, name), value);
    }

private:
    // Função utilitária profissional para reportar erros exatos
    void CheckCompileErrors(GLuint object, std::string type)
    {
        int success;
        char infoLog[1024];
        if (type != "PROGRAM") {
            glGetShaderiv(object, GL_COMPILE_STATUS, &success);
            if (!success) {
                glGetShaderInfoLog(object, 1024, NULL, infoLog);
                std::cout << "| ERRO::SHADER: Compilação falhou: " << type << "\n"
                          << infoLog << "\n -- --------------------------------------------------- -- "
                          << std::endl;
            }
        } else {
            glGetProgramiv(object, GL_LINK_STATUS, &success);
            if (!success) {
                glGetProgramInfoLog(object, 1024, NULL, infoLog);
                std::cout << "| ERRO::SHADER: Linkagem falhou: " << type << "\n"
                          << infoLog << "\n -- --------------------------------------------------- -- "
                          << std::endl;
            }
        }
    }
};
#endif //UNITY_SHELL_WAYLAND_SHADER_H
