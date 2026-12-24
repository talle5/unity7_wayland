#ifndef UNITY_WALLPAPER_VIEW_H
#define UNITY_WALLPAPER_VIEW_H

#include "Nux/View.h"
#include "NuxGraphics/TextureManager.h"
#include "unity-shared/MockableBaseWindow.h"

#include <string>

namespace unity
{

class WallpaperView : public nux::View
{
public:
    explicit WallpaperView(MockableBaseWindow *parent = nullptr);
    ~WallpaperView() override;

    WallpaperView(WallpaperView const &)            = delete;
    WallpaperView &operator=(WallpaperView const &) = delete;

    void LoadTextures(std::string const &resources_dir);
    void ReleaseTextures();

    void Resize(int width, int height);
    [[nodiscard]] std::string GetName() const { return "UnityWallpaper"; }

protected:
    void Draw(nux::GraphicsEngine &GfxContext, bool force_draw) override;
    void DrawContent(nux::GraphicsEngine &GfxContext, bool force_draw) override;

private:
    MockableBaseWindow *parent_ = nullptr;
    nux::TextureId wallpaper_tex_ = nux::kInvalidTextureId;
    nux::TextureId sheen_tex_     = nux::kInvalidTextureId;
    nux::TextureId noise_tex_     = nux::kInvalidTextureId;
    nux::TextureId pattern_tex_   = nux::kInvalidTextureId;
};

} // namespace unity

#endif // UNITY_WALLPAPER_VIEW_H
