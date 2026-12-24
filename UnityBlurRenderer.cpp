#include "UnityBlurRenderer.h"

#include <algorithm>
#include <cstdlib>
#include <iostream>

namespace mir::graphics
{
// Exact interface from /usr/include/mirplatform/mir/graphics/platform.h (avoids pulling
// unused <boost/program_options/options_description.hpp> from that header).
class Framebuffer
{
    public:
    Framebuffer()          = default;
    virtual ~Framebuffer() = default;

    virtual auto size() const -> geometry::Size = 0;
};
} // namespace mir::graphics

namespace unity::compositor
{

// Minimal OutputSurface proxy so mir::renderer::gl::Renderer can render either
// directly to the real output (without swapping) or into an offscreen FBO.
class BlurProxyOutputSurface : public mir::graphics::gl::OutputSurface
{
    public:
    explicit BlurProxyOutputSurface(std::unique_ptr<mir::graphics::gl::OutputSurface> real)
        : real_(std::move(real))
    {
    }

    mir::graphics::gl::OutputSurface *real() const { return real_.get(); }

    void set_target_fbo(GLuint fbo) { target_fbo_ = fbo; }

    void bind() override
    {
        if (target_fbo_ != 0) {
            glBindFramebuffer(GL_FRAMEBUFFER, target_fbo_);
        } else {
            glBindFramebuffer(GL_FRAMEBUFFER, 0);
            real_->bind();
        }
    }

    void make_current() override { real_->make_current(); }
    void release_current() override { real_->release_current(); }

    auto commit() -> std::unique_ptr<mir::graphics::Framebuffer> override
    {
        // Defer real swap until UnityBlurRenderer::render() finishes compositing
        return {};
    }

    auto size() const -> mir::geometry::Size override { return real_->size(); }
    auto layout() const -> Layout override { return real_->layout(); }

    private:
    std::unique_ptr<mir::graphics::gl::OutputSurface> real_;
    GLuint target_fbo_ = 0;
};

namespace
{

constexpr int kBlurPad = 16;

GLuint CompileShader(GLenum type, char const *src, char const *label)
{
    GLuint const shader = glCreateShader(type);
    if (!shader) {
        return 0;
    }

    glShaderSource(shader, 1, &src, nullptr);
    glCompileShader(shader);

    GLint ok = 0;
    glGetShaderiv(shader, GL_COMPILE_STATUS, &ok);
    if (!ok) {
        GLint log_len = 0;
        glGetShaderiv(shader, GL_INFO_LOG_LENGTH, &log_len);
        std::string log(static_cast<std::size_t>(log_len > 0 ? log_len : 1), '\0');
        glGetShaderInfoLog(shader, log_len, nullptr, log.data());
        std::cerr << "[Unity-Blur] Shader compile error (" << label << "): " << log << std::endl;
        glDeleteShader(shader);
        return 0;
    }

    return shader;
}

GLuint LinkProgram(char const *vs_src, char const *fs_src, char const *label)
{
    GLuint const vs = CompileShader(GL_VERTEX_SHADER, vs_src, label);
    GLuint const fs = CompileShader(GL_FRAGMENT_SHADER, fs_src, label);
    if (!vs || !fs) {
        if (vs)
            glDeleteShader(vs);
        if (fs)
            glDeleteShader(fs);
        return 0;
    }

    GLuint const prog = glCreateProgram();
    glAttachShader(prog, vs);
    glAttachShader(prog, fs);
    glBindAttribLocation(prog, 0, "a_pos");
    glLinkProgram(prog);

    glDeleteShader(vs);
    glDeleteShader(fs);

    GLint linked = 0;
    glGetProgramiv(prog, GL_LINK_STATUS, &linked);
    if (!linked) {
        GLint log_len = 0;
        glGetProgramiv(prog, GL_INFO_LOG_LENGTH, &log_len);
        std::string log(static_cast<std::size_t>(log_len > 0 ? log_len : 1), '\0');
        glGetProgramInfoLog(prog, log_len, nullptr, log.data());
        std::cerr << "[Unity-Blur] Program link error (" << label << "): " << log << std::endl;
        glDeleteProgram(prog);
        return 0;
    }

    return prog;
}

GLuint CreateColorTexture(int w, int h)
{
    GLuint tex = 0;
    glGenTextures(1, &tex);
    glBindTexture(GL_TEXTURE_2D, tex);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, w, h, 0, GL_RGBA, GL_UNSIGNED_BYTE, nullptr);
    return tex;
}

bool ApproxMatch(mir::geometry::Rectangle const &r, BlurRegion const &b)
{
    constexpr int kTol = 2;
    return std::abs(r.top_left.x.as_int() - b.match_x) <= kTol
           && std::abs(r.top_left.y.as_int() - b.match_y) <= kTol
           && std::abs(r.size.width.as_int() - b.match_w) <= kTol
           && std::abs(r.size.height.as_int() - b.match_h) <= kTol;
}

} // namespace

void UnityBlurBridge::SetRegion(BlurRegion region)
{
    std::lock_guard<std::mutex> lock(mutex_);
    for (auto &existing : regions_) {
        if (existing.tag == region.tag) {
            existing = std::move(region);
            return;
        }
    }
    regions_.push_back(std::move(region));
}

void UnityBlurBridge::ClearRegion(std::string const &tag)
{
    std::lock_guard<std::mutex> lock(mutex_);
    std::erase_if(regions_, [&tag](BlurRegion const &r) { return r.tag == tag; });
}

std::vector<BlurRegion> UnityBlurBridge::Snapshot() const
{
    std::lock_guard<std::mutex> lock(mutex_);
    return regions_;
}

namespace
{

std::unique_ptr<BlurProxyOutputSurface>
MakeProxy(std::unique_ptr<mir::graphics::gl::OutputSurface> output,
          BlurProxyOutputSurface **out_raw, mir::graphics::gl::OutputSurface **out_real)
{
    auto proxy = std::make_unique<BlurProxyOutputSurface>(std::move(output));
    *out_raw   = proxy.get();
    *out_real  = proxy->real();
    return proxy;
}

} // namespace

UnityBlurRenderer::UnityBlurRenderer(
    std::shared_ptr<mir::graphics::GLRenderingProvider> gl_provider,
    std::unique_ptr<mir::graphics::gl::OutputSurface> output,
    std::shared_ptr<UnityBlurBridge> blur_bridge)
    : blur_bridge_(std::move(blur_bridge)),
      inner_(std::move(gl_provider), MakeProxy(std::move(output), &proxy_, &real_output_))
{
}

UnityBlurRenderer::~UnityBlurRenderer() = default;

void UnityBlurRenderer::set_viewport(mir::geometry::Rectangle const &rect)
{
    viewport_ = rect;
    inner_.set_viewport(rect);
}

void UnityBlurRenderer::set_output_transform(glm::mat2 const &transform)
{ inner_.set_output_transform(transform); }

void UnityBlurRenderer::set_output_filter(MirOutputFilter filter)
{ static_cast<mir::renderer::Renderer &>(inner_).set_output_filter(filter); }

void UnityBlurRenderer::suspend() { static_cast<mir::renderer::Renderer &>(inner_).suspend(); }

bool UnityBlurRenderer::EnsureGLInitialized() const
{
    if (gl_ready_) {
        return true;
    }
    if (gl_init_attempted_) {
        return false;
    }
    gl_init_attempted_ = true;

    static constexpr char const *kCopyVS = R"(
attribute vec2 a_pos;
uniform vec4 u_uv_rect;
varying vec2 v_uv;
void main()
{
    v_uv = mix(u_uv_rect.xy, u_uv_rect.zw, a_pos);
    gl_Position = vec4(a_pos * 2.0 - 1.0, 0.0, 1.0);
}
)";

    static constexpr char const *kCopyFS = R"(
precision mediump float;
uniform sampler2D u_tex;
varying vec2 v_uv;
void main()
{
    gl_FragColor = texture2D(u_tex, v_uv);
}
)";

    static constexpr char const *kBlurVS = R"(
attribute vec2 a_pos;
varying vec2 v_uv;
void main()
{
    v_uv = a_pos;
    gl_Position = vec4(a_pos * 2.0 - 1.0, 0.0, 1.0);
}
)";

    static constexpr char const *kBlurFS = R"(
precision mediump float;
uniform sampler2D u_tex;
uniform vec2 u_dir;
varying vec2 v_uv;
void main()
{
    vec3 sum = texture2D(u_tex, v_uv).rgb * 0.2270270270;
    sum += texture2D(u_tex, v_uv + u_dir * 1.0).rgb * 0.1945945946;
    sum += texture2D(u_tex, v_uv - u_dir * 1.0).rgb * 0.1945945946;
    sum += texture2D(u_tex, v_uv + u_dir * 2.0).rgb * 0.1216216216;
    sum += texture2D(u_tex, v_uv - u_dir * 2.0).rgb * 0.1216216216;
    sum += texture2D(u_tex, v_uv + u_dir * 3.0).rgb * 0.0540540541;
    sum += texture2D(u_tex, v_uv - u_dir * 3.0).rgb * 0.0540540541;
    sum += texture2D(u_tex, v_uv + u_dir * 4.0).rgb * 0.0162162162;
    sum += texture2D(u_tex, v_uv - u_dir * 4.0).rgb * 0.0162162162;
    gl_FragColor = vec4(sum, 1.0);
}
)";

    static constexpr char const *kCompVS = R"(
attribute vec2 a_pos;
uniform vec4 u_blur_uv;
uniform vec4 u_shell_uv;
varying vec2 v_blur_uv;
varying vec2 v_shell_uv;
varying vec2 v_local;
void main()
{
    v_blur_uv = mix(u_blur_uv.xy, u_blur_uv.zw, a_pos);
    v_shell_uv = mix(u_shell_uv.xy, u_shell_uv.zw, a_pos);
    v_local = a_pos;
    gl_Position = vec4(a_pos * 2.0 - 1.0, 0.0, 1.0);
}
)";

    static constexpr char const *kCompFS = R"(
precision mediump float;
uniform sampler2D u_blur_tex;
uniform sampler2D u_shell_tex;
uniform float u_alpha;
uniform vec2 u_rect_size;
uniform float u_round_br;
varying vec2 v_blur_uv;
varying vec2 v_shell_uv;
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
    vec3 blurred = texture2D(u_blur_tex, v_blur_uv).rgb;
    vec3 shell_pm = texture2D(u_shell_tex, v_shell_uv).rgb;
    float lum = dot(shell_pm, vec3(0.299, 0.587, 0.114));
    float eff_alpha = clamp(u_alpha + lum * 0.85, 0.0, 1.0);
    gl_FragColor = vec4(blurred * (1.0 - eff_alpha) + shell_pm, corner_alpha);
}
)";

    copy_prog_ = LinkProgram(kCopyVS, kCopyFS, "copy");
    blur_prog_ = LinkProgram(kBlurVS, kBlurFS, "blur");
    comp_prog_ = LinkProgram(kCompVS, kCompFS, "comp");
    if (!copy_prog_ || !blur_prog_ || !comp_prog_) {
        return false;
    }

    copy_u_uv_rect_   = glGetUniformLocation(copy_prog_, "u_uv_rect");
    copy_u_tex_       = glGetUniformLocation(copy_prog_, "u_tex");
    blur_u_dir_       = glGetUniformLocation(blur_prog_, "u_dir");
    blur_u_tex_       = glGetUniformLocation(blur_prog_, "u_tex");
    comp_u_blur_uv_   = glGetUniformLocation(comp_prog_, "u_blur_uv");
    comp_u_shell_uv_  = glGetUniformLocation(comp_prog_, "u_shell_uv");
    comp_u_blur_tex_  = glGetUniformLocation(comp_prog_, "u_blur_tex");
    comp_u_shell_tex_ = glGetUniformLocation(comp_prog_, "u_shell_tex");
    comp_u_alpha_     = glGetUniformLocation(comp_prog_, "u_alpha");
    comp_u_rect_size_ = glGetUniformLocation(comp_prog_, "u_rect_size");
    comp_u_round_br_  = glGetUniformLocation(comp_prog_, "u_round_br");

    static constexpr GLfloat kQuad[] = {
        0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f, 1.0f, 1.0f,
    };

    glGenBuffers(1, &quad_vbo_);
    glBindBuffer(GL_ARRAY_BUFFER, quad_vbo_);
    glBufferData(GL_ARRAY_BUFFER, sizeof(kQuad), kQuad, GL_STATIC_DRAW);

    gl_ready_ = true;
    std::cout << "[Unity-Blur] GPU backdrop blur shaders initialized (OK)" << std::endl;
    return true;
}

bool UnityBlurRenderer::EnsureBuffers(int cap_w, int cap_h, int half_w, int half_h) const
{
    if (!capture_tex_ || capture_w_ != cap_w || capture_h_ != cap_h) {
        if (capture_tex_)
            glDeleteTextures(1, &capture_tex_);
        capture_tex_ = CreateColorTexture(cap_w, cap_h);
        capture_w_   = cap_w;
        capture_h_   = cap_h;
    }

    if (!ping_fbo_ || !pong_fbo_ || half_w_ != half_w || half_h_ != half_h) {
        if (ping_fbo_)
            glDeleteFramebuffers(1, &ping_fbo_);
        if (ping_tex_)
            glDeleteTextures(1, &ping_tex_);
        if (pong_fbo_)
            glDeleteFramebuffers(1, &pong_fbo_);
        if (pong_tex_)
            glDeleteTextures(1, &pong_tex_);

        ping_tex_ = CreateColorTexture(half_w, half_h);
        glGenFramebuffers(1, &ping_fbo_);
        glBindFramebuffer(GL_FRAMEBUFFER, ping_fbo_);
        glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, ping_tex_, 0);
        if (glCheckFramebufferStatus(GL_FRAMEBUFFER) != GL_FRAMEBUFFER_COMPLETE) {
            return false;
        }

        pong_tex_ = CreateColorTexture(half_w, half_h);
        glGenFramebuffers(1, &pong_fbo_);
        glBindFramebuffer(GL_FRAMEBUFFER, pong_fbo_);
        glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, pong_tex_, 0);
        if (glCheckFramebufferStatus(GL_FRAMEBUFFER) != GL_FRAMEBUFFER_COMPLETE) {
            return false;
        }

        half_w_ = half_w;
        half_h_ = half_h;
    }

    return true;
}

bool UnityBlurRenderer::EnsureShellFbo(int out_w, int out_h) const
{
    if (shell_fbo_ && shell_w_ == out_w && shell_h_ == out_h) {
        return true;
    }

    if (shell_fbo_)
        glDeleteFramebuffers(1, &shell_fbo_);
    if (shell_tex_)
        glDeleteTextures(1, &shell_tex_);

    shell_tex_ = CreateColorTexture(out_w, out_h);
    glGenFramebuffers(1, &shell_fbo_);
    glBindFramebuffer(GL_FRAMEBUFFER, shell_fbo_);
    glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, shell_tex_, 0);
    if (glCheckFramebufferStatus(GL_FRAMEBUFFER) != GL_FRAMEBUFFER_COMPLETE) {
        return false;
    }

    shell_w_ = out_w;
    shell_h_ = out_h;
    return true;
}

bool UnityBlurRenderer::EnsureBackdropTex(int out_w, int out_h) const
{
    if (backdrop_tex_ && backdrop_w_ == out_w && backdrop_h_ == out_h) {
        return true;
    }

    if (backdrop_tex_)
        glDeleteTextures(1, &backdrop_tex_);
    backdrop_tex_ = CreateColorTexture(out_w, out_h);
    backdrop_w_   = out_w;
    backdrop_h_   = out_h;
    return true;
}

void UnityBlurRenderer::RestoreBackdropToOutput(int out_w, int out_h) const
{
    real_output_->bind();
    glViewport(0, 0, out_w, out_h);
    glDisable(GL_BLEND);
    glDisable(GL_SCISSOR_TEST);
    glDisable(GL_DEPTH_TEST);
    glDisable(GL_CULL_FACE);

    glBindBuffer(GL_ARRAY_BUFFER, quad_vbo_);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 2 * sizeof(GLfloat), nullptr);
    glUseProgram(copy_prog_);
    glUniform4f(copy_u_uv_rect_, 0.0f, 0.0f, 1.0f, 1.0f);
    glUniform1i(copy_u_tex_, 0);
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, backdrop_tex_);
    glDrawArrays(GL_TRIANGLE_STRIP, 0, 4);
}

bool UnityBlurRenderer::BlurRegionIntoPing(BlurRegion const &region, int out_w, int out_h,
                                           float &u0, float &v0, float &u1, float &v1) const
{
    int const bx0 = std::clamp(region.blur_x, 0, out_w);
    int const by0 = std::clamp(region.blur_y, 0, out_h);
    int const bx1 = std::clamp(region.blur_x + region.blur_w, 0, out_w);
    int const by1 = std::clamp(region.blur_y + region.blur_h, 0, out_h);
    int const bw  = bx1 - bx0;
    int const bh  = by1 - by0;
    if (bw <= 0 || bh <= 0) {
        return false;
    }

    int const cx0 = std::max(0, bx0 - kBlurPad);
    int const cy0 = std::max(0, by0 - kBlurPad);
    int const cx1 = std::min(out_w, bx1 + kBlurPad);
    int const cy1 = std::min(out_h, by1 + kBlurPad);
    int const cw  = cx1 - cx0;
    int const ch  = cy1 - cy0;
    int const hw  = std::max(1, cw / 2);
    int const hh  = std::max(1, ch / 2);

    int const cap_gl_y  = out_h - cy1;
    int const blur_gl_y = out_h - by1;

    if (!EnsureBuffers(cw, ch, hw, hh)) {
        return false;
    }

    glDisable(GL_BLEND);
    glDisable(GL_SCISSOR_TEST);
    glDisable(GL_DEPTH_TEST);
    glDisable(GL_CULL_FACE);

    glBindBuffer(GL_ARRAY_BUFFER, quad_vbo_);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 2 * sizeof(GLfloat), nullptr);

    // Downsample padded slice from backdrop_tex_ -> ping_fbo_
    float const bu0 = static_cast<float>(cx0) / static_cast<float>(out_w);
    float const bu1 = static_cast<float>(cx1) / static_cast<float>(out_w);
    float const bv0 = static_cast<float>(cap_gl_y) / static_cast<float>(out_h);
    float const bv1 = static_cast<float>(cap_gl_y + ch) / static_cast<float>(out_h);

    glBindFramebuffer(GL_FRAMEBUFFER, ping_fbo_);
    glViewport(0, 0, hw, hh);
    glUseProgram(copy_prog_);
    glUniform4f(copy_u_uv_rect_, bu0, bv0, bu1, bv1);
    glUniform1i(copy_u_tex_, 0);
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, backdrop_tex_);
    glDrawArrays(GL_TRIANGLE_STRIP, 0, 4);

    // 3 iterations of separable Gaussian H+V blur in half resolution
    glUseProgram(blur_prog_);
    glUniform1i(blur_u_tex_, 0);
    static constexpr float kRadii[] = {1.0f, 2.0f, 3.0f};
    for (float const radius : kRadii) {
        glBindFramebuffer(GL_FRAMEBUFFER, pong_fbo_);
        glUniform2f(blur_u_dir_, radius / static_cast<float>(hw), 0.0f);
        glBindTexture(GL_TEXTURE_2D, ping_tex_);
        glDrawArrays(GL_TRIANGLE_STRIP, 0, 4);

        glBindFramebuffer(GL_FRAMEBUFFER, ping_fbo_);
        glUniform2f(blur_u_dir_, 0.0f, radius / static_cast<float>(hh));
        glBindTexture(GL_TEXTURE_2D, pong_tex_);
        glDrawArrays(GL_TRIANGLE_STRIP, 0, 4);
    }

    u0 = static_cast<float>(bx0 - cx0) / static_cast<float>(cw);
    u1 = static_cast<float>(bx1 - cx0) / static_cast<float>(cw);
    v0 = static_cast<float>(blur_gl_y - cap_gl_y) / static_cast<float>(ch);
    v1 = static_cast<float>(blur_gl_y + bh - cap_gl_y) / static_cast<float>(ch);
    return true;
}

void UnityBlurRenderer::CompositeBlurredRegion(BlurRegion const &region, int out_w, int out_h,
                                               float u0, float v0, float u1, float v1) const
{
    int const bx0 = std::clamp(region.blur_x, 0, out_w);
    int const by0 = std::clamp(region.blur_y, 0, out_h);
    int const bx1 = std::clamp(region.blur_x + region.blur_w, 0, out_w);
    int const by1 = std::clamp(region.blur_y + region.blur_h, 0, out_h);
    int const bw  = bx1 - bx0;
    int const bh  = by1 - by0;
    if (bw <= 0 || bh <= 0) {
        return;
    }

    int const blur_gl_y = out_h - by1;
    float const su0     = static_cast<float>(bx0) / static_cast<float>(out_w);
    float const su1     = static_cast<float>(bx1) / static_cast<float>(out_w);
    float const sv0     = static_cast<float>(blur_gl_y) / static_cast<float>(out_h);
    float const sv1     = static_cast<float>(blur_gl_y + bh) / static_cast<float>(out_h);

    real_output_->bind();
    glViewport(bx0, blur_gl_y, bw, bh);
    glDisable(GL_BLEND);
    glDisable(GL_SCISSOR_TEST);
    glDisable(GL_DEPTH_TEST);
    glDisable(GL_CULL_FACE);

    glBindBuffer(GL_ARRAY_BUFFER, quad_vbo_);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 2 * sizeof(GLfloat), nullptr);

    glUseProgram(comp_prog_);
    glUniform4f(comp_u_blur_uv_, u0, v0, u1, v1);
    glUniform4f(comp_u_shell_uv_, su0, sv0, su1, sv1);
    glUniform1f(comp_u_alpha_, region.overlay_alpha);
    glUniform2f(comp_u_rect_size_, static_cast<float>(bw), static_cast<float>(bh));
    glUniform1f(comp_u_round_br_, region.round_bottom_right);

    bool const need_blend = (region.round_bottom_right > 0.0f);
    if (need_blend) {
        glEnable(GL_BLEND);
        glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    }

    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, ping_tex_);
    glUniform1i(comp_u_blur_tex_, 0);

    glActiveTexture(GL_TEXTURE1);
    glBindTexture(GL_TEXTURE_2D, shell_tex_);
    glUniform1i(comp_u_shell_tex_, 1);

    glDrawArrays(GL_TRIANGLE_STRIP, 0, 4);

    if (need_blend) {
        glDisable(GL_BLEND);
    }

    // Unbind texture unit 1 so Mir's renderer only sees clean state
    glActiveTexture(GL_TEXTURE1);
    glBindTexture(GL_TEXTURE_2D, 0);
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, 0);

    if (!first_blur_logged_) {
        first_blur_logged_ = true;
        GLenum const err   = glGetError();
        std::cout << "[Unity-Blur] First backdrop blur pass: " << region.tag << " (" << bw << "x"
                  << bh << " at " << bx0 << "," << by0 << ", glError=0x" << std::hex << err
                  << std::dec << ")" << std::endl;
    }
}

auto UnityBlurRenderer::render(mir::graphics::RenderableList const &renderables) const
    -> std::unique_ptr<mir::graphics::Framebuffer>
{
    static bool const blur_disabled = []() {
        char const *env = std::getenv("UNITY_DISABLE_BLUR");
        return env && env[0] == '1';
    }();
    static int dbg_frames = 0;

    if (blur_disabled) {
        proxy_->set_target_fbo(0);
        inner_.render(renderables);
        return real_output_->commit();
    }

    auto const regions = blur_bridge_ ? blur_bridge_->Snapshot() : std::vector<BlurRegion>{};
    int const out_w    = viewport_.size.width.as_int();
    int const out_h    = viewport_.size.height.as_int();

    // Always restore full output viewport before Mir renders (prevents stale blur viewport)
    auto restore_mir_state = [this, out_w, out_h]() {
        glBindFramebuffer(GL_FRAMEBUFFER, 0);
        real_output_->bind();
        if (out_w > 0 && out_h > 0) {
            glViewport(0, 0, out_w, out_h);
        }
        glActiveTexture(GL_TEXTURE1);
        glBindTexture(GL_TEXTURE_2D, 0);
        glActiveTexture(GL_TEXTURE0);
        glBindTexture(GL_TEXTURE_2D, 0);
        glBindBuffer(GL_ARRAY_BUFFER, 0);
        glUseProgram(0);
        glDisable(GL_SCISSOR_TEST);
        glDisable(GL_DEPTH_TEST);
        glDisable(GL_CULL_FACE);
        glEnable(GL_BLEND);
    };

    // Fast path: no active blur regions
    if (regions.empty() || out_w <= 0 || out_h <= 0) {
        proxy_->set_target_fbo(0);
        inner_.render(renderables);
        return real_output_->commit();
    }

    mir::graphics::RenderableList backdrop_list;
    mir::graphics::RenderableList overlay_list;
    std::vector<BlurRegion> matched_regions;

    backdrop_list.reserve(renderables.size());
    for (auto const &r : renderables) {
        auto const pos = r->screen_position();
        bool is_blur   = false;
        for (auto const &region : regions) {
            if (region.active && ApproxMatch(pos, region)) {
                matched_regions.push_back(region);
                overlay_list.push_back(r);
                is_blur = true;
                break;
            }
        }
        if (!is_blur) {
            backdrop_list.push_back(r);
        }
    }

    if (overlay_list.empty()) {
        proxy_->set_target_fbo(0);
        restore_mir_state();
        inner_.render(renderables);
        return real_output_->commit();
    }

    if (dbg_frames < 5) {
        ++dbg_frames;
        std::cout << "[Unity-Blur-DBG] frame=" << dbg_frames << " out=" << out_w << "x" << out_h
                  << " total=" << renderables.size() << " backdrop=" << backdrop_list.size()
                  << " overlay=" << overlay_list.size() << std::endl;
        for (auto const &r : renderables) {
            auto const p = r->screen_position();
            std::cout << "  renderable (" << p.top_left.x.as_int() << "," << p.top_left.y.as_int()
                      << " " << p.size.width.as_int() << "x" << p.size.height.as_int() << ")"
                      << std::endl;
        }
    }

    // 1. Initialize GL & offscreen textures BEFORE rendering backdrop
    real_output_->make_current();
    bool const can_blur
        = EnsureGLInitialized() && EnsureShellFbo(out_w, out_h) && EnsureBackdropTex(out_w, out_h);

    if (!can_blur) {
        proxy_->set_target_fbo(0);
        restore_mir_state();
        inner_.render(renderables);
        return real_output_->commit();
    }

    // 2. Render backdrop (wallpaper + app windows) directly to real output
    proxy_->set_target_fbo(0);
    real_output_->make_current();
    restore_mir_state();
    inner_.render(backdrop_list);

    // Record the exact FBO Mir actually rendered the backdrop into (never rely on
    // real_output_->bind())
    GLint real_fbo = 0;
    glGetIntegerv(GL_FRAMEBUFFER_BINDING, &real_fbo);

    // 3. Snapshot crisp backdrop into backdrop_tex_
    glColorMask(GL_TRUE, GL_TRUE, GL_TRUE, GL_TRUE);
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, backdrop_tex_);
    glCopyTexSubImage2D(GL_TEXTURE_2D, 0, 0, 0, 0, 0, out_w, out_h);
    GLenum const e_copy = glGetError();

    // 4. Render shell overlays into offscreen shell_fbo_ (separate from real_fbo)
    proxy_->set_target_fbo(shell_fbo_);
    glBindFramebuffer(GL_FRAMEBUFFER, shell_fbo_);
    glViewport(0, 0, out_w, out_h);
    inner_.render(overlay_list);

    // 5. Restore crisp full-screen backdrop onto real_fbo
    glBindFramebuffer(GL_FRAMEBUFFER, static_cast<GLuint>(real_fbo));
    glViewport(0, 0, out_w, out_h);
    glDisable(GL_BLEND);
    glDisable(GL_SCISSOR_TEST);
    glDisable(GL_DEPTH_TEST);
    glDisable(GL_CULL_FACE);
    glBindBuffer(GL_ARRAY_BUFFER, quad_vbo_);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 2 * sizeof(GLfloat), nullptr);
    glUseProgram(copy_prog_);
    glUniform4f(copy_u_uv_rect_, 0.0f, 0.0f, 1.0f, 1.0f);
    glUniform1i(copy_u_tex_, 0);
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, backdrop_tex_);
    glDrawArrays(GL_TRIANGLE_STRIP, 0, 4);
    GLenum const e_rest = glGetError();

    // 6. Blur & composite each shell slice onto real_fbo
    for (auto const &region : matched_regions) {
        float u0 = 0.0f, v0 = 0.0f, u1 = 1.0f, v1 = 1.0f;
        if (BlurRegionIntoPing(region, out_w, out_h, u0, v0, u1, v1)) {
            int const bx0 = std::clamp(region.blur_x, 0, out_w);
            int const by0 = std::clamp(region.blur_y, 0, out_h);
            int const bx1 = std::clamp(region.blur_x + region.blur_w, 0, out_w);
            int const by1 = std::clamp(region.blur_y + region.blur_h, 0, out_h);
            int const bw  = bx1 - bx0;
            int const bh  = by1 - by0;
            if (bw > 0 && bh > 0) {
                int const blur_gl_y = out_h - by1;
                float const su0     = static_cast<float>(bx0) / static_cast<float>(out_w);
                float const su1     = static_cast<float>(bx1) / static_cast<float>(out_w);
                float const sv0     = static_cast<float>(blur_gl_y) / static_cast<float>(out_h);
                float const sv1 = static_cast<float>(blur_gl_y + bh) / static_cast<float>(out_h);

                glBindFramebuffer(GL_FRAMEBUFFER, static_cast<GLuint>(real_fbo));
                glViewport(bx0, blur_gl_y, bw, bh);
                glDisable(GL_BLEND);
                glDisable(GL_SCISSOR_TEST);
                glDisable(GL_DEPTH_TEST);
                glDisable(GL_CULL_FACE);

                glBindBuffer(GL_ARRAY_BUFFER, quad_vbo_);
                glEnableVertexAttribArray(0);
                glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 2 * sizeof(GLfloat), nullptr);

                glUseProgram(comp_prog_);
                glUniform4f(comp_u_blur_uv_, u0, v0, u1, v1);
                glUniform4f(comp_u_shell_uv_, su0, sv0, su1, sv1);
                glUniform1f(comp_u_alpha_, region.overlay_alpha);
                glUniform2f(comp_u_rect_size_, static_cast<float>(bw), static_cast<float>(bh));
                glUniform1f(comp_u_round_br_, region.round_bottom_right);

                bool const need_blend = (region.round_bottom_right > 0.0f);
                if (need_blend) {
                    glEnable(GL_BLEND);
                    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
                }

                glActiveTexture(GL_TEXTURE0);
                glBindTexture(GL_TEXTURE_2D, ping_tex_);
                glUniform1i(comp_u_blur_tex_, 0);

                glActiveTexture(GL_TEXTURE1);
                glBindTexture(GL_TEXTURE_2D, shell_tex_);
                glUniform1i(comp_u_shell_tex_, 1);

                glDrawArrays(GL_TRIANGLE_STRIP, 0, 4);

                if (need_blend) {
                    glDisable(GL_BLEND);
                }

                glActiveTexture(GL_TEXTURE1);
                glBindTexture(GL_TEXTURE_2D, 0);
                glActiveTexture(GL_TEXTURE0);
                glBindTexture(GL_TEXTURE_2D, 0);

                if (!first_blur_logged_) {
                    first_blur_logged_ = true;
                    GLenum const err   = glGetError();
                    std::cout << "[Unity-Blur] First backdrop blur pass: " << region.tag << " ("
                              << bw << "x" << bh << " at " << bx0 << "," << by0
                              << ", real_fbo=" << real_fbo << ", shell_fbo=" << shell_fbo_
                              << ", glError=0x" << std::hex << err << std::dec << ")" << std::endl;
                }
            }
        }
    }
    (void)e_copy;
    (void)e_rest;

    glBindFramebuffer(GL_FRAMEBUFFER, static_cast<GLuint>(real_fbo));
    glViewport(0, 0, out_w, out_h);
    glActiveTexture(GL_TEXTURE1);
    glBindTexture(GL_TEXTURE_2D, 0);
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, 0);
    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glUseProgram(0);
    glDisable(GL_SCISSOR_TEST);
    glDisable(GL_DEPTH_TEST);
    glDisable(GL_CULL_FACE);
    glEnable(GL_BLEND);

    return real_output_->commit();
}

} // namespace unity::compositor
