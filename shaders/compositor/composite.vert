attribute vec2 a_pos;
uniform vec4 u_uv_rect;
varying vec2 v_uv;
varying vec2 v_local;
void main()
{
    v_uv = mix(u_uv_rect.xy, u_uv_rect.zw, a_pos);
    v_local = a_pos;
    gl_Position = vec4(a_pos * 2.0 - 1.0, 0.0, 1.0);
}
