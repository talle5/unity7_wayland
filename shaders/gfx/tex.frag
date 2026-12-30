in vec2 v_uv;
out vec4 frag_color;

uniform sampler2D u_tex;
uniform vec4 u_color;
uniform int u_alpha_only;

void main()
{
    vec4 sample_col = texture(u_tex, v_uv);
    vec4 out_col = (u_alpha_only != 0)
        ? vec4(u_color.rgb, u_color.a * sample_col.r)
        : (sample_col * u_color);

    if (out_col.a <= 0.001) {
        discard;
    }
    frag_color = out_col;
}
