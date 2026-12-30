in vec2 v_local_pos;
in float v_uv_y;
out vec4 frag_color;

uniform vec4 u_rect;
uniform float u_radius;
uniform float u_border_width;
uniform vec4 u_fill_color;
uniform vec4 u_fill_color_bottom;
uniform vec4 u_border_color;

float rounded_box_sdf(vec2 p, vec2 half_size, float r)
{
    vec2 q = abs(p) - half_size + vec2(r);
    return length(max(q, 0.0)) + min(max(q.x, q.y), 0.0) - r;
}

void main()
{
    vec2 size = max(u_rect.zw, vec2(1.0));
    vec2 half_size = size * 0.5;
    float r = clamp(u_radius, 0.0, min(half_size.x, half_size.y));

    float dist = rounded_box_sdf(v_local_pos - half_size, half_size, r);
    float aa = max(fwidth(dist), 0.75);
    float outer_alpha = 1.0 - smoothstep(-aa * 0.5, aa * 0.5, dist);

    vec4 color = mix(u_fill_color, u_fill_color_bottom, v_uv_y);
    if (u_border_width > 0.0) {
        float inner_alpha = 1.0 - smoothstep(-aa * 0.5, aa * 0.5, dist + u_border_width);
        color = mix(u_border_color, color, inner_alpha);
    }

    float final_alpha = color.a * outer_alpha;
    if (final_alpha <= 0.001) {
        discard;
    }

    frag_color = vec4(color.rgb, final_alpha);
}
