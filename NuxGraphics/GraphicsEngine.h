#pragma once

#include "GLRenderStates.h"
#include "IOpenGLTexture.h"
#include "Math/Point.h"
#include "Rect.h"
#include "TextureManager.h"
#include "color/Color.h"
#include "stb_truetype.h"

#include <epoxy/gl.h>
#include <list>
#include <string>
#include <vector>

namespace nux
{

class Area;
class InputArea;
class InputAreaProximity;
class BaseWindow;

class GraphicsEngine
{
    private:
    static constexpr int kFontAtlasSize = 512;

    Point2D<float> m_mouse_position{};
    int viewport_width_  = 1;
    int viewport_height_ = 1;
    int scale_factor_    = 1;

    GLuint shader_program_ = 0;
    GLuint tex_program_    = 0;
    GLuint active_program_ = 0;
    GLuint vao_            = 0;
    GLuint vbo_            = 0;

    GLint u_viewport_          = -1;
    GLint u_rect_              = -1;
    GLint u_radius_            = -1;
    GLint u_border_width_      = -1;
    GLint u_fill_color_        = -1;
    GLint u_fill_color_bottom_ = -1;
    GLint u_border_color_      = -1;

    GLint u_tex_viewport_   = -1;
    GLint u_tex_rect_       = -1;
    GLint u_tex_uv_rect_    = -1;
    GLint u_tex_color_      = -1;
    GLint u_tex_alpha_only_ = -1;
    GLint u_tex_sampler_    = -1;

    GLuint font_texture_ = 0;
    stbtt_bakedchar font_cdata_[96]{};
    float font_ascent_       = 0.0f;
    float font_pixel_height_ = 0.0f;
    bool font_loaded_        = false;

    std::vector<Geometry> clip_stack_;
    GLRenderStates render_states_;

    bool gl_initialized_ = false;
    bool is_gles_        = false;

    void UseProgram(GLuint program);
    void ApplyCurrentClip();

    public:
    GraphicsEngine();
    ~GraphicsEngine();

    GraphicsEngine(const GraphicsEngine &)            = delete;
    GraphicsEngine &operator=(const GraphicsEngine &) = delete;

    bool InitializeGL();
    void ShutdownGL();
    [[nodiscard]] bool IsGLInitialized() const { return gl_initialized_; }

    Point2D<float> GetMousePosition() const { return m_mouse_position; }

    void SetMousePosition(float x, float y)
    {
        m_mouse_position.x = x;
        m_mouse_position.y = y;
    }

    static GraphicsEngine &GetPtr()
    {
        static GraphicsEngine instance;
        return instance;
    }

    InputArea *keyboard_focus_ = nullptr;
    InputArea *mouse_focus_    = nullptr;
    std::list<InputArea *> keyboard_grab_stack_;
    std::list<InputAreaProximity *> area_proximities_;

    void ComputeLayoutNow(Area *area)
    {
        if (area) {}
    }

    void RenderCompositor(Area *root_view)
    {
        if (!root_view) {
            return;
        }

        BeginFrame();
        EndFrame();
    }

    void SetViewport(int x, int y, int w, int h);
    void SetLogicalViewport(int logical_w, int logical_h, int scale_factor = 1);
    [[nodiscard]] int GetViewportWidth() const { return viewport_width_; }
    [[nodiscard]] int GetViewportHeight() const { return viewport_height_; }

    void PushClippingRectangle(Geometry const &rect);
    void PopClippingRectangle();

    GLRenderStates &GetRenderStates() { return render_states_; }
    [[nodiscard]] bool UsingGLSLCodePath() const { return true; }

    void Clear(float r, float g, float b, float a);
    void BeginFrame();
    void EndFrame();

    void QRP_Color(int x, int y, int w, int h, RGBA const &color);
    void QRP_ColorGradientV(int x, int y, int w, int h, RGBA const &top_color,
                            RGBA const &bottom_color);
    void QRP_RoundedRect(int x, int y, int w, int h, float radius, RGBA const &color);
    void QRP_BorderRect(int x, int y, int w, int h, float radius, float border_width,
                        RGBA const &fill, RGBA const &border);

    void QRP_1Tex(int x, int y, int w, int h, IOpenGLBaseTexture *tex,
                  RGBA const &tint = RGBA(1.0f, 1.0f, 1.0f, 1.0f));
    void QRP_1Tex(int x, int y, int w, int h, TextureId tex_id,
                  RGBA const &tint = RGBA(1.0f, 1.0f, 1.0f, 1.0f));
    void QRP_1TexTiled(int x, int y, int w, int h, IOpenGLBaseTexture *tex,
                       RGBA const &tint = RGBA(1.0f, 1.0f, 1.0f, 1.0f));
    void QRP_1TexTiled(int x, int y, int w, int h, TextureId tex_id,
                       RGBA const &tint = RGBA(1.0f, 1.0f, 1.0f, 1.0f));
    void QRP_1TexUV(float x, float y, float w, float h, GLuint tex_id, float u0, float v0,
                    float u1, float v1, RGBA const &tint, bool alpha_only = false);

    bool LoadFont(std::string const &ttf_path, float pixel_height);
    void DrawText(std::string const &text, float x, float y, RGBA const &color);
    [[nodiscard]] float MeasureTextWidth(std::string const &text) const;
    [[nodiscard]] float GetFontHeight() const { return font_pixel_height_; }
    [[nodiscard]] bool IsFontLoaded() const { return font_loaded_; }

    bool IsGLES2() const { return is_gles_; }
    bool SupportNPOT() const { return true; }
    bool SupportShaders() const { return true; }
};

} // namespace nux
