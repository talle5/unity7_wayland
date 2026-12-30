attribute vec2 a_pos;
uniform vec2 u_viewport;
uniform vec4 u_rect;
uniform vec4 u_uv_rect;
varying mediump vec2 v_texcoord;
void main()
{
    vec2 px = u_rect.xy + a_pos * u_rect.zw;
    v_texcoord = mix(u_uv_rect.xy, u_uv_rect.zw, a_pos);
    vec2 ndc = (px / u_viewport) * 2.0 - 1.0;
    gl_Position = vec4(ndc.x, -ndc.y, 0.0, 1.0);
}
