#version 300 es
precision mediump float;
in vec2 f_uv;
uniform vec4 color;
out vec4 f;
void main() {
    vec2 uv = f_uv * 2.0 - 1.0;
    float d = pow(abs(uv.x), 5.0) + pow(abs(uv.y), 5.0);
    float alpha = 1.0 - smoothstep(0.9, 1.1, d);
    if (alpha <= 0.0) discard;
    f = vec4(color.rgb, color.a * alpha);
}