@EXTENSION@
precision mediump float;
uniform float u_alpha;
varying vec2 v_texcoord;
@FRAGMENT@
void main()
{
    gl_FragColor = sample_to_rgba(v_texcoord) * u_alpha;
}
