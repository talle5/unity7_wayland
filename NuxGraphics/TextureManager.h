#pragma once

#include <GLES3/gl3.h>
#include <string>
#include <unordered_map>
#include <iostream>
#include "stb_image.h"

namespace nux {

class TextureManager {
private:
    // O nosso "Cofre" (Cache). Associa um nome/caminho ao ID da Placa Gráfica
    std::unordered_map<std::string, GLuint> texture_cache_;

    TextureManager() = default;

public:
    // Proíbe cópias (Singleton estrito)
    TextureManager(const TextureManager&) = delete;
    TextureManager& operator=(const TextureManager&) = delete;

    static TextureManager& Get() {
        static TextureManager instance;
        return instance;
    }

    // Método 1: Carregar do Disco (Para aplicações normais: Firefox, Terminal, etc.)
    GLuint GetTextureFromFile(const std::string& path) {
        if (path.empty()) return 0;
        
        // Se já estiver na cache, devolve imediatamente!
        if (texture_cache_.count(path)) return texture_cache_[path];

        int w, h, ch;
        unsigned char* data = stbi_load(path.c_str(), &w, &h, &ch, 4);
        if (!data) {
            std::cerr << "❌ [TextureManager] Falha ao carregar ficheiro: " << path << std::endl;
            return 0;
        }

        GLuint tex = UploadToGPU(data, w, h);
        stbi_image_free(data);
        
        texture_cache_[path] = tex;
        return tex;
    }

    // Método 2: Carregar da RAM (Para os ícones embutidos do Sistema)
    GLuint GetTextureFromMemory(const std::string& unique_name, const unsigned char* buffer, int length) {
        if (buffer == nullptr || length == 0) return 0;

        if (texture_cache_.count(unique_name)) return texture_cache_[unique_name];

        int w, h, ch;
        unsigned char* data = stbi_load_from_memory(buffer, length, &w, &h, &ch, 4);
        if (!data) {
            std::cerr << "❌ [TextureManager] Falha ao descomprimir memória: " << unique_name << std::endl;
            return 0;
        }

        GLuint tex = UploadToGPU(data, w, h);
        stbi_image_free(data);
        
        texture_cache_[unique_name] = tex;
        return tex;
    }

private:
    // Lógica isolada para enviar para o OpenGL
    GLuint UploadToGPU(unsigned char* data, int w, int h) {
        GLuint tex;
        glGenTextures(1, &tex);
        glBindTexture(GL_TEXTURE_2D, tex);
        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, w, h, 0, GL_RGBA, GL_UNSIGNED_BYTE, data);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
        return tex;
    }
};

} // namespace nux