layout(location = 0) in vec2 a_pos;
uniform vec2 u_viewport;
uniform vec4 u_rect;
out vec2 v_local_pos;
out float v_uv_y;

void main()
{
    vec2 pixel_pos = u_rect.xy + a_pos * u_rect.zw;
    v_local_pos = a_pos * u_rect.zw;
    v_uv_y = a_pos.y;
    vec2 ndc = (pixel_pos / max(u_viewport, vec2(1.0))) * 2.0 - 1.0;
    gl_Position = vec4(ndc.x, -ndc.y, 0.0, 1.0);
}
