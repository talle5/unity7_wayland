attribute vec2 a_pos;
uniform vec2 u_viewport;
uniform vec4 u_rect;
varying mediump vec2 v_local;
varying mediump vec2 v_size;
void main()
{
    vec2 px = u_rect.xy + a_pos * u_rect.zw;
    v_local = a_pos * u_rect.zw;
    v_size = u_rect.zw;
    vec2 ndc = (px / u_viewport) * 2.0 - 1.0;
    gl_Position = vec4(ndc.x, -ndc.y, 0.0, 1.0);
}
