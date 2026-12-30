precision mediump float;
uniform vec2 u_half_size;
uniform float u_top_radius;
uniform float u_blur;
uniform float u_y_offset;
uniform float u_opacity;
varying vec2 v_rel;
float sdTopRoundedBox(vec2 p, vec2 b, float r_top)
{
    float r = (p.y < 0.0) ? r_top : 0.0;
    vec2 q = abs(p) - b + vec2(r);
    return min(max(q.x, q.y), 0.0) + length(max(q, 0.0)) - r;
}
void main()
{
    float d_win = sdTopRoundedBox(v_rel, u_half_size, u_top_radius);
    if (d_win <= 0.0) {
        discard;
    }
    float d_sh = max(sdTopRoundedBox(v_rel - vec2(0.0, u_y_offset), u_half_size, u_top_radius), 0.0);
    float t = d_sh / max(u_blur, 1.0);
    float alpha = u_opacity * exp(-t * t * 3.2);
    if (alpha <= 0.002) {
        discard;
    }
    gl_FragColor = vec4(0.0, 0.0, 0.0, alpha);
}
