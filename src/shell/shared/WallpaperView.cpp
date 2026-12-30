#include "WallpaperView.h"

#include <algorithm>
#include <cstdlib>
#include <iostream>

#include "gfx/GraphicsEngine.h"

namespace unity {

WallpaperView::WallpaperView() = default;

WallpaperView::~WallpaperView() {
    ReleaseTextures();
}

void WallpaperView::LoadTextures(std::string const& resources_dir) {
    auto& tm = nux::TextureManager::Instance();
    if (char const* env_wp = std::getenv("UNITY_WALLPAPER"); env_wp && *env_wp) {
        wallpaper_tex_ = tm.Load(env_wp);
        std::cout << "[Unity-Wallpaper] Custom wallpaper \"" << env_wp
                  << "\": " << (wallpaper_tex_ ? "OK" : "FALHA") << std::endl;
    }

    sheen_tex_ = tm.Load(resources_dir + "/dash_sheen.png");
    noise_tex_ = tm.Load(resources_dir + "/dash_noise.png", 0, 0, true);
    pattern_tex_ = tm.Load(resources_dir + "/pattern_overlay.png", 0, 0, true);

    std::cout << "[Unity-Wallpaper] Textures loaded ("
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
}

void WallpaperView::Draw(nux::GraphicsEngine& gfx, bool /*force_draw*/) {
    nux::Geometry const& geo = GetGeometry();
    if (geo.width <= 0 || geo.height <= 0) {
        return;
    }

    gfx.PushClippingRectangle(geo);
    if (auto const* wallpaper = nux::TextureManager::Instance().Get(wallpaper_tex_)) {
        float const texture_w = static_cast<float>(std::max<uint16_t>(1, wallpaper->width));
        float const texture_h = static_cast<float>(std::max<uint16_t>(1, wallpaper->height));
        float const view_w = static_cast<float>(geo.width);
        float const view_h = static_cast<float>(geo.height);
        float const scale = std::max(view_w / texture_w, view_h / texture_h);
        int const draw_w = static_cast<int>(texture_w * scale + 0.5f);
        int const draw_h = static_cast<int>(texture_h * scale + 0.5f);
        gfx.QRP_1Tex(geo.x + (geo.width - draw_w) / 2, geo.y + (geo.height - draw_h) / 2, draw_w,
                     draw_h, wallpaper_tex_);
    } else {
        gfx.QRP_ColorGradientV(geo.x, geo.y, geo.width, geo.height, nux::colors::WallpaperTop,
                               nux::colors::WallpaperBottom);

        int const glow1_d = std::max(geo.width, geo.height);
        gfx.QRP_RoundedRect(geo.x + geo.width - (glow1_d * 3) / 5, geo.y - glow1_d / 3, glow1_d,
                            glow1_d, static_cast<float>(glow1_d) * 0.5f,
                            nux::colors::WallpaperWarmGlow.WithAlpha(0.16f));

        int const glow2_d = (std::max(geo.width, geo.height) * 3) / 4;
        gfx.QRP_RoundedRect(geo.x - glow2_d / 3, geo.y + geo.height / 5, glow2_d, glow2_d,
                            static_cast<float>(glow2_d) * 0.5f, nux::colors::WallpaperMagentaGlow);

        gfx.QRP_ColorGradientV(geo.x, geo.y + (geo.height * 2) / 5, geo.width, (geo.height * 3) / 5,
                               nux::colors::WallpaperWarmGlow.WithAlpha(0.00f),
                               nux::colors::WallpaperWarmGlow.WithAlpha(0.10f));

        if (sheen_tex_) {
            gfx.QRP_1Tex(geo.x, geo.y, geo.width, geo.height, sheen_tex_,
                         nux::colors::White.WithAlpha(0.24f));
        }
        if (pattern_tex_) {
            gfx.QRP_1TexTiled(geo.x, geo.y, geo.width, geo.height, pattern_tex_,
                              nux::colors::White.WithAlpha(0.05f));
        }
        if (noise_tex_) {
            gfx.QRP_1TexTiled(geo.x, geo.y, geo.width, geo.height, noise_tex_,
                              nux::colors::White.WithAlpha(0.06f));
        }
    }
    gfx.PopClippingRectangle();
}

}  // namespace unity
