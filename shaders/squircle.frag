#version 300 es
precision mediump float;

in vec2 vTexCoord;
in vec2 vPos;
out vec4 FragColor;

uniform vec2 size;
uniform float radius; // O raio dos cantos (ex: 12.0)
uniform vec4 baseColor; // A cor de fundo do "vidro" do ícone
uniform sampler2D iconTexture;
uniform int drawIcon; // 0 = Desenha o Vidro, 1 = Desenha o PNG
uniform float hover;

// Função matemática SDF para cantos perfeitamente arredondados
float sdRoundedBox(vec2 p, vec2 b, float r) {
    vec2 q = abs(p) - b + r;
    return min(max(q.x, q.y), 0.0) + length(max(q, 0.0)) - r;
}

void main() {
    if (drawIcon == 1) {
        // Apenas recorta e mostra a textura do PNG
        FragColor = texture(iconTexture, vTexCoord);
    } else {
        // Desenha a base translúcida do ícone (O "Squircle" do Unity)
        vec2 center = size * 0.5;
        float dist = sdRoundedBox(vPos - center, center, radius);

        // Anti-aliasing matemático (Bordas suaves, sem serrilhado)
        float alpha = 1.0 - smoothstep(-1.0, 1.0, dist);

        // O Efeito Backlight: Adiciona até 25% de luz branca ao RGB base
        vec3 finalColor = baseColor.rgb + vec3(hover * 0.25);

        FragColor = vec4(finalColor, baseColor.a * alpha);
    }
}