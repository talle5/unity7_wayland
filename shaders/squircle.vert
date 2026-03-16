#version 300 es
layout(location = 0) in vec2 aPos;
layout(location = 1) in vec2 aTexCoord;

out vec2 vTexCoord;
out vec2 vPos;

uniform mat4 projection;
uniform vec2 offset;
uniform vec2 size;
uniform float hover;

void main() {
    vec2 center = size * 0.5;

    // Efeito de Zoom: Aumenta até 10% dependendo do hover
    float scale = 1.0 + (hover * 0.10);
    vec2 scaledPos = (aPos * size - center) * scale + center;

    vec2 screenPos = scaledPos + offset;
    gl_Position = projection * vec4(screenPos, 0.0, 1.0);
    
    vTexCoord = aTexCoord;
    vPos = aPos * size; // Posição local em pixels para o Fragment Shader
}