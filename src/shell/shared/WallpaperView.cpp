#include "WallpaperView.h"

#include <algorithm>
#include <cstdlib>
#include <iostream>

#include "nux/graphics/GraphicsEngine.h"

namespace unity {

WallpaperView::WallpaperView(MockableBaseWindow* parent) : parent_(parent) {}

WallpaperView::~WallpaperView() {
    ReleaseTextures();
}

void WallpaperView::LoadTextures(std::string const& resources_dir) {
    auto& tm = nux::TextureManager::Instance();
    if (char const* env_wp = std::getenv("UNITY_WALLPAPER"); env_wp && *env_wp) {
        wallpaper_tex_ = tm.Load(env_wp);
        std::cout << "[Unity-Wallpaper] Custom "
                     "wallpaper \""
                  << env_wp << "\": " << (wallpaper_tex_ ? "OK" : "FALHA") << std::endl;
    }

    sheen_tex_ = tm.Load(resources_dir + "/dash_sheen.png");
    noise_tex_ = tm.Load(resources_dir + "/dash_noise.png", 0, 0, true);
    pattern_tex_ = tm.Load(resources_dir + "/pattern_overlay.png", 0, 0, true);

    std::cout << "[Unity-Wallpaper] Textures "
                 "loaded ("
              << "sheen=" << (sheen_tex_ ? "OK" : "FALHA")
              << ", noise=" << (noise_tex_ ? "OK" : "FALHA")
              << ", pattern=" << (pattern_tex_ ? "OK" : "FALHA") << ")" << std::endl;
}

void WallpaperView::ReleaseTextures() {
    wallpaper_tex_ = nux::kInvalidTextureId;
    sheen_tex_ = nux::kInvalidTextureId;
    noise_tex_ = nux::kInvalidTextureId;
    pattern_tex_ = nux::kInvalidTextureId;
}

void WallpaperView::Resize(int width, int height) {
    int const safe_w = width > 0 ? width : 1;
    int const safe_h = height > 0 ? height : 1;

    SetMinimumSize(safe_w, safe_h);
    SetMaximumSize(safe_w, safe_h);
    SetGeometry(nux::Geometry(0, 0, safe_w, safe_h));

    if (parent_) {
        parent_->SetGeometry(nux::Geometry(0, 0, safe_w, safe_h));
    }
}

void WallpaperView::Draw(nux::GraphicsEngine& GfxContext, bool /*force_draw*/) {
    nux::Geometry const& geo = GetGeometry();
    if (geo.width <= 0 || geo.height <= 0) {
        return;
    }

    GfxContext.PushClippingRectangle(geo);

    if (auto const* wp = nux::TextureManager::Instance().Get(wallpaper_tex_)) {
        float const tw = static_cast<float>(std::max<uint16_t>(1, wp->width));
        float const th = static_cast<float>(std::max<uint16_t>(1, wp->height));
        float const gw = static_cast<float>(geo.width);
        float const gh = static_cast<float>(geo.height);
        float const scale = std::max(gw / tw, gh / th);
        int const draw_w = static_cast<int>(tw * scale + 0.5f);
        int const draw_h = static_cast<int>(th * scale + 0.5f);
        int const draw_x = geo.x + (geo.width - draw_w) / 2;
        int const draw_y = geo.y + (geo.height - draw_h) / 2;
        GfxContext.QRP_1Tex(draw_x, draw_y, draw_w, draw_h, wallpaper_tex_);
    } else {
        // Authentic nostalgic Ubuntu Unity 7
        // aubergine-to-warm-orange backdrop
        GfxContext.QRP_ColorGradientV(geo.x, geo.y, geo.width, geo.height,
                                      nux::RGBA(0.294f, 0.078f, 0.239f,
                                                1.0f),  // #4B143D
                                      nux::RGBA(0.173f, 0.000f, 0.118f,
                                                1.0f));  // #2C001E

        // Upper-right warm Ubuntu orange glow
        int const glow1_d = std::max(geo.width, geo.height);
        GfxContext.QRP_RoundedRect(geo.x + geo.width - (glow1_d * 3) / 5, geo.y - glow1_d / 3,
                                   glow1_d, glow1_d, static_cast<float>(glow1_d) * 0.5f,
                                   nux::RGBA(0.867f, 0.282f, 0.078f, 0.16f));

        // Mid-left soft magenta-aubergine glow
        int const glow2_d = (std::max(geo.width, geo.height) * 3) / 4;
        GfxContext.QRP_RoundedRect(geo.x - glow2_d / 3, geo.y + geo.height / 5, glow2_d, glow2_d,
                                   static_cast<float>(glow2_d) * 0.5f,
                                   nux::RGBA(0.550f, 0.125f, 0.360f, 0.18f));

        // Lower-center subtle warm band
        GfxContext.QRP_ColorGradientV(
            geo.x, geo.y + (geo.height * 2) / 5, geo.width, (geo.height * 3) / 5,
            nux::RGBA(0.867f, 0.282f, 0.078f, 0.00f), nux::RGBA(0.867f, 0.282f, 0.078f, 0.10f));

        // Diagonal Unity sheen
        if (sheen_tex_) {
            GfxContext.QRP_1Tex(geo.x, geo.y, geo.width, geo.height, sheen_tex_,
                                nux::RGBA(1.0f, 1.0f, 1.0f, 0.24f));
        }

        // Subtle tiled micro-pattern & grain to
        // prevent flat banding
        if (pattern_tex_) {
            GfxContext.QRP_1TexTiled(geo.x, geo.y, geo.width, geo.height, pattern_tex_,
                                     nux::RGBA(1.0f, 1.0f, 1.0f, 0.05f));
        }
        if (noise_tex_) {
            GfxContext.QRP_1TexTiled(geo.x, geo.y, geo.width, geo.height, noise_tex_,
                                     nux::RGBA(1.0f, 1.0f, 1.0f, 0.06f));
        }
    }

    GfxContext.PopClippingRectangle();
}

void WallpaperView::DrawContent(nux::GraphicsEngine& GfxContext, bool force_draw) {
    nux::View::DrawContent(GfxContext, force_draw);
}

}  // namespace unity
