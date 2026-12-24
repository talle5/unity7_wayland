/*
 * Copyright (C) 2011 Canonical Ltd
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License version 3 as
 * published by the Free Software Foundation.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program.  If not, see <http://www.gnu.org/licenses/>.
 *
 * Authored by: Jason Smith <jason.smith@canonical.com>
 */

#ifndef SWITCHERVIEW_H
#define SWITCHERVIEW_H

#include "Nux/View.h"
#include "NuxCore/ModernSignals.h"
#include "NuxCore/Rect.h"
#include "NuxGraphics/TextureManager.h"
#include "SwitcherModel.h"
#include "unity-shared/MockableBaseWindow.h"

#include <string>
#include <vector>

namespace unity::switcher
{

/**
 * Unity 7 Alt+Tab Switcher overlay view.
 *
 * Modernized C++23 port: renders directly with nux::GraphicsEngine and
 * nux::TextureManager using the official Unity 7 150px/200px SVG assets.
 */
class SwitcherView : public nux::View
{
    public:
    using Ptr = std::shared_ptr<SwitcherView>;

    explicit SwitcherView(MockableBaseWindow *parent = nullptr);
    ~SwitcherView() override;

    SwitcherView(SwitcherView const &)            = delete;
    SwitcherView &operator=(SwitcherView const &) = delete;

    void LoadTextures(std::string const &resources_dir);
    void ReleaseTextures();

    void SetModel(SwitcherModel::Ptr model);
    [[nodiscard]] SwitcherModel::Ptr GetModel() const { return model_; }

    void Resize(int width, int height);
    [[nodiscard]] nux::Geometry GetBackgroundGeometry() const;

    // Returns the index of the icon at (x, y) in view coordinates, or -1 if none.
    [[nodiscard]] int IconIndexAt(float x, float y) const;

    bool HandleMouseMove(float x, float y);
    bool HandleMouseLeave();
    bool HandleMouseClick(float x, float y);
    bool HandleScroll(double delta_y);

    nux::SimpleSignal<void(int)> icon_hovered;
    nux::SimpleSignal<void(int)> icon_clicked;
    nux::SimpleSignal<void()> request_next;
    nux::SimpleSignal<void()> request_prev;
    nux::SimpleSignal<void()> request_cancel;

    protected:
    void Draw(nux::GraphicsEngine &gfx_context, bool force_draw) override;
    void DrawContent(nux::GraphicsEngine &gfx_context, bool force_draw) override;

    private:
    void EnsureIconTexture(launcher::LauncherIcon::Ptr const &icon);
    void ComputeLayout(nux::Geometry &bg_geo, std::vector<nux::Geometry> &tile_geos) const;
    std::string TruncateText(nux::GraphicsEngine &gfx_context, std::string const &text,
                             float max_width) const;

    MockableBaseWindow *parent_ = nullptr;
    SwitcherModel::Ptr model_;

    int view_width_    = 1366;
    int view_height_   = 768;
    int hovered_index_ = -1;

    // Layout metrics matching Unity 7 SwitcherView
    int tile_size_    = 96;
    int icon_spacing_ = 16;
    int padding_x_    = 32;
    int padding_top_  = 28;
    int label_height_ = 36;
    int padding_bot_  = 20;

    // Official Unity 7 Switcher textures
    nux::TextureId bg_tex_            = nux::kInvalidTextureId;
    nux::TextureId tile_shadow_tex_   = nux::kInvalidTextureId;
    nux::TextureId tile_glow_tex_     = nux::kInvalidTextureId;
    nux::TextureId tile_back_tex_     = nux::kInvalidTextureId;
    nux::TextureId tile_selected_tex_ = nux::kInvalidTextureId;
    nux::TextureId tile_edge_tex_     = nux::kInvalidTextureId;
    nux::TextureId tile_shine_tex_    = nux::kInvalidTextureId;
    nux::TextureId bfb_tex_           = nux::kInvalidTextureId;
};

} // namespace unity::switcher

#endif // SWITCHERVIEW_H
