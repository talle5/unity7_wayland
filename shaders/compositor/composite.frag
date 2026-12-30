precision mediump float;
uniform sampler2D u_blur_tex;
uniform sampler2D u_shell_tex;
uniform float u_alpha;
uniform vec2 u_rect_size;
uniform float u_round_br;
varying vec2 v_uv;
varying vec2 v_local;
void main()
{
    float corner_alpha = 1.0;
    if (u_round_br > 0.0) {
        vec2 px = v_local * u_rect_size;
        vec2 c = vec2(u_rect_size.x - u_round_br, u_round_br);
        if (px.x > c.x && px.y < c.y) {
            float d = length(px - c);
            corner_alpha = clamp(u_round_br + 0.5 - d, 0.0, 1.0);
            if (corner_alpha <= 0.001) {
                discard;
            }
        }
    }

    vec3 blurred  = texture2D(u_blur_tex, v_uv).rgb;
    vec3 shell_pm = texture2D(u_shell_tex, v_uv).rgb;
    float lum     = dot(shell_pm, vec3(0.299, 0.587, 0.114));
    float eff_a   = clamp(u_alpha + lum * 0.85, 0.0, 1.0);
    gl_FragColor  = vec4(blurred * (1.0 - eff_a) + shell_pm, corner_alpha);
}
