#pragma once
#include <string>
#include <unordered_map>
#include <GLES2/gl2.h>
#include "NuxGraphics/stb_image.h"

// O ficheiro gerado pelo comando: xxd -i unity_atlas.png > unity_atlas.h
#include "unity_atlas.h" 

namespace unity {

// O nosso "Ponteiro" para a Placa Gráfica
struct SpriteUV {
    float u1, v1; // Canto superior esquerdo
    float u2, v2; // Canto inferior direito
};

class AssetManager {
private:
    GLuint atlas_texture_id_{0};
    std::unordered_map<std::string, SpriteUV> sprite_registry_;

    AssetManager() {} // Singleton

public:
    static AssetManager& Get() {
        static AssetManager instance;
        return instance;
    }

    void Initialize() {
        // 1. DESCOMPRIME A MATRIZ ÚNICA EM TEMPO DE EXECUÇÃO
        int width, height, channels;
        unsigned char *data = stbi_load_from_memory(
            unity_atlas_png, unity_atlas_png_len, // A matriz do xxd
            &width, &height, &channels, 4
        );

        // 2. ENVIA PARA A VRAM
        glGenTextures(1, &atlas_texture_id_);
        glBindTexture(GL_TEXTURE_2D, atlas_texture_id_);
        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, width, height, 0, GL_RGBA, GL_UNSIGNED_BYTE, data);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
        stbi_image_free(data);

        // 3. MAPEAR OS "PONTEIROS" (Coordenadas Matemáticas)
        // Supondo um Atlas de 128x128, e ícones de 64x64
        // Matemática do UV: posição_do_pixel / tamanho_total_da_imagem
        
        // Ícone do Dash (Canto Superior Esquerdo: x=0, y=0)
        sprite_registry_["bfb"] = {0.0f, 0.0f, 0.5f, 0.5f}; 
        
        // Ícone da Lixeira (Canto Superior Direito: x=64, y=0)
        sprite_registry_["trash"] = {0.5f, 0.0f, 1.0f, 0.5f};
    }

    GLuint GetAtlasID() const { return atlas_texture_id_; }
    
    SpriteUV GetSprite(const std::string& name) {
        if (sprite_registry_.count(name)) return sprite_registry_[name];
        return {0.0f, 0.0f, 1.0f, 1.0f}; // Retorna a imagem toda em caso de erro
    }
};

} // namespace unity