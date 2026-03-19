#pragma once

// =========================================================================
// 1. GAVETA DE SHADERS (Código limpo e isolado)
// =========================================================================
namespace Shaders
{
    // --- Shaders para Retângulos Sólidos (Cores) ---
    inline const char* RectVS = R"(#version 300 es
        layout(location=0) in vec2 p;
        uniform mat4 pr;
        void main() {
            gl_Position = pr * vec4(p, 0.0, 1.0);
        }
    )";

    inline const char* RectFS = R"(#version 300 es
        precision mediump float;
        uniform vec4 c;
        out vec4 f;
        void main() {
            f = c;
        }
    )";

    // --- Shaders para Texturas (Imagens) ---
    inline const char* TexVS = R"(#version 300 es
        layout(location=0) in vec2 p;
        layout(location=1) in vec2 uv;
        out vec2 f_uv;
        uniform mat4 pr;
        void main() {
            // ADEUS 'model' fantasma! Apenas projetamos os pixels na tela.
            gl_Position = pr * vec4(p, 0.0, 1.0);
            f_uv = uv;
        }
    )";

    inline const char* TexFS = R"(#version 300 es
        precision mediump float;
        in vec2 f_uv;
        uniform sampler2D tex;
        out vec4 f;
        void main() {
            f = texture(tex, f_uv);
        }
    )";
}