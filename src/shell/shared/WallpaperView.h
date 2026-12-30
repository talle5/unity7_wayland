#ifndef UNITY_WALLPAPER_VIEW_H
#define UNITY_WALLPAPER_VIEW_H

#include <string>

#include "nux/core/BaseWindow.h"
#include "nux/core/View.h"
#include "nux/graphics/TextureManager.h"

namespace unity {

class WallpaperView : public nux::View {
public:
    explicit WallpaperView(nux::BaseWindow* parent = nullptr);
    ~WallpaperView() override;

    WallpaperView(WallpaperView const&) = delete;
    WallpaperView& operator=(WallpaperView const&) = delete;

    void LoadTextures(std::string const& resources_dir) override;
    void ReleaseTextures() override;

    void Resize(int width, int height) override;
    static constexpr char const* kName = "UnityWallpaper";

protected:
    void Draw(nux::GraphicsEngine& GfxContext, bool force_draw) override;
    void DrawContent(nux::GraphicsEngine& GfxContext, bool force_draw) override;

private:
    nux::BaseWindow* parent_ = nullptr;
    nux::TextureId wallpaper_tex_ = nux::kInvalidTextureId;
    nux::TextureId sheen_tex_ = nux::kInvalidTextureId;
    nux::TextureId noise_tex_ = nux::kInvalidTextureId;
    nux::TextureId pattern_tex_ = nux::kInvalidTextureId;
};

}  // namespace unity

#endif  // UNITY_WALLPAPER_VIEW_H
