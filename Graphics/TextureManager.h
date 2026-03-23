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
        auto base_path = "/home/talles/Documentos/code/c++/unity/" + path;
        // Se já estiver na cache, devolve imediatamente!
        if (texture_cache_.contains(base_path)) return texture_cache_[base_path];

        int w, h, ch;
        unsigned char* data = stbi_load(base_path.c_str(), &w, &h, &ch, 4);
        if (!data) {
            std::cerr << "❌ [TextureManager] Falha ao carregar ficheiro: " <<base_path << std::endl;
            return 0;
        }

        GLuint tex = UploadToGPU(data, w, h);
        stbi_image_free(data);
        
        texture_cache_[base_path] = tex;
        return tex;
    }

    // Método 2: Carregar da RAM (Para os ícones embutidos do Sistema)
    GLuint GetTextureFromMemory(const std::string& unique_name, const unsigned char* buffer, int length) {
        if (buffer == nullptr || length == 0) return 0;

        if (texture_cache_.contains(unique_name)) return texture_cache_[unique_name];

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
    static GLuint UploadToGPU(const unsigned char* data, int w, int h) {
        GLuint tex;
        glGenTextures(1, &tex);
        glBindTexture(GL_TEXTURE_2D, tex);

        // Garante suporte a PNGs com transparência
        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, w, h, 0, GL_RGBA, GL_UNSIGNED_BYTE, data);

        // O SEGREDO: Usar apenas GL_LINEAR impede que o OpenGL exija Mipmaps!
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

        // Impede que a textura repita e cause bordas estranhas
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);

        return tex;
    }
};

} // namespace nux