#version 300 es
precision mediump float;

in vec2 f_uv; // <-- Ele recebe exatamente o mesmo nome!

uniform sampler2D tex;
out vec4 f;
void main() {
    f = texture(tex, f_uv);
}