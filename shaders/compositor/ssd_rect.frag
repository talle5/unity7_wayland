precision mediump float;
uniform vec4 u_color_top;
uniform vec4 u_color_bot;
uniform float u_top_radius;
uniform float u_border_w;
uniform vec4 u_border_color;
varying vec2 v_local;
varying vec2 v_size;
void main()
{
    vec2 size = v_size;
    float alpha = 1.0;
    float border_mask = 0.0;

    if (u_top_radius > 0.0) {
        if (v_local.y < u_top_radius) {
            float dx = min(v_local.x, size.x - v_local.x);
            if (dx < u_top_radius) {
                vec2 corner = vec2(u_top_radius - dx, u_top_radius - v_local.y);
                float dist = length(corner);
                alpha = clamp(u_top_radius + 0.5 - dist, 0.0, 1.0);
                if (u_border_w > 0.0) {
                    float inner = u_top_radius - u_border_w;
                    border_mask = clamp(dist - inner + 0.5, 0.0, 1.0);
                }
            }
        }
    }

    if (u_border_w > 0.0) {
        if (v_local.x < u_border_w || v_local.x > size.x - u_border_w ||
            v_local.y < u_border_w || v_local.y > size.y - u_border_w) {
            border_mask = 1.0;
        }
    }

    float t = clamp(v_local.y / max(size.y, 1.0), 0.0, 1.0);
    vec4 fill = mix(u_color_top, u_color_bot, t);
    vec4 col = mix(fill, u_border_color, border_mask);
    col.a *= alpha;
    if (col.a <= 0.002) {
        discard;
    }
    gl_FragColor = col;
}
