precision mediump float;
uniform sampler2D u_tex;
uniform vec4 u_color;
uniform float u_alpha_only;
varying vec2 v_uv;
void main()
{
    vec4 s = texture2D(u_tex, v_uv);
    vec4 col = mix(s * u_color, vec4(u_color.rgb, s.a * u_color.a), u_alpha_only);
    if (col.a <= 0.002) {
        discard;
    }
    gl_FragColor = col;
}
