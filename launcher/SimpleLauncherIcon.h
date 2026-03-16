#ifndef SIMPLELAUNCHERICON_H
#define SIMPLELAUNCHERICON_H

#include "../NuxGraphics/GraphicsEngine.h"
#include "LauncherIcon.h"
#include <GLES3/gl3.h>
#include <string>
#include "../launcher_bfb_png.h"
#include "NuxGraphics/stb_image.h"
#include "../NuxGraphics/TextureManager.h"

namespace unity::launcher
{
class SimpleLauncherIcon : public LauncherIcon
{
    public:
    float hover_progress_;
    GLuint my_texture_id_{0};
    std::string icon_path;

    SimpleLauncherIcon(IconType type) : LauncherIcon(type), hover_progress_(0) {
        if (my_texture_id_ == 0) {
            my_texture_id_ = nux::TextureManager::Get().GetTextureFromMemory(
                "bfb_icon_fallback", launcher_bfb_png, launcher_bfb_png_len);
        }
    }

    void DrawContent(nux::GraphicsEngine &engine, bool force_draw, nux::Geometry const &geo)
    {
        engine.render.DrawTexture(geo.x, geo.y, geo.width, geo.height, my_texture_id_);
    }
};
} // namespace unity::launcher

#endif
