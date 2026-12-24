/*
 * Copyright (C) 2010-2014 Canonical Ltd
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
 * Authored by: Neil Jagdish Patel <neil.patel@canonical.com>
 */

#ifndef UNITY_DASH_VIEW_H_
#define UNITY_DASH_VIEW_H_

#include "Nux/View.h"
#include "NuxCore/ModernSignals.h"
#include "NuxGraphics/TextureManager.h"
#include "unity-shared/MockableBaseWindow.h"

#include <cstdint>
#include <memory>
#include <string>
#include <vector>

namespace unity::dash
{

enum class DashLens { HOME = 0, APPS, FILES, MUSIC, VIDEO, PHOTOS };

struct DashAppEntry {
    std::string desktop_id;
    std::string wm_class;
    std::string name;
    std::string exec;
    std::string icon_name;
    std::string icon_path;
    std::string categories;
    bool loaded_texture     = false;
    nux::TextureId icon_tex = nux::kInvalidTextureId;
};

class DashView : public nux::View
{
    public:
    explicit DashView(MockableBaseWindow *parent = nullptr);
    ~DashView() override;

    DashView(DashView const &)            = delete;
    DashView &operator=(DashView const &) = delete;

    void LoadTextures(std::string const &resources_dir);
    void ReleaseTextures();

    void RefreshApplications();
    [[nodiscard]] DashAppEntry const *FindAppByIdOrTitle(std::string const &app_id,
                                                         std::string const &title) const;

    void AboutToShow();
    void AboutToHide();
    void Resize(int width, int height);

    bool HandleMouseMove(float x, float y);
    bool HandleMouseLeave();
    bool HandleMouseClick(float x, float y);
    bool HandleScroll(double delta_y);
    bool HandleKeyPress(uint32_t keyval, uint32_t unicode_char);

    [[nodiscard]] std::string const &GetSearchQuery() const;
    [[nodiscard]] std::string GetName() const;

    nux::Signal<void()> request_hide;
    nux::Signal<void(std::string const &)> app_launched;

    protected:
    void Draw(nux::GraphicsEngine &gfx_context, bool force_draw) override;
    void DrawContent(nux::GraphicsEngine &gfx_context, bool force_draw) override;

    private:
    void RebuildFilteredList();
    void EnsureSelectionVisible();
    void LaunchEntry(DashAppEntry const &entry);
    std::string TruncateText(nux::GraphicsEngine &gfx_context, std::string const &text,
                             float max_width) const;

    MockableBaseWindow *parent_ = nullptr;

    std::vector<DashAppEntry> all_apps_;
    std::vector<std::size_t> filtered_indices_;

    std::string search_query_;
    DashLens active_lens_ = DashLens::HOME;
    int selected_index_   = 0;
    int hovered_index_    = -1;
    int hovered_lens_     = -1;
    bool close_hovered_   = false;
    float scroll_y_       = 0.0f;

    // Official Unity 7 Dash textures
    nux::TextureId sheen_tex_               = nux::kInvalidTextureId;
    nux::TextureId noise_tex_               = nux::kInvalidTextureId;
    nux::TextureId right_border_tex_        = nux::kInvalidTextureId;
    nux::TextureId bottom_border_tex_       = nux::kInvalidTextureId;
    nux::TextureId bottom_right_corner_tex_ = nux::kInvalidTextureId;
    nux::TextureId glow_tex_                = nux::kInvalidTextureId;
    nux::TextureId search_magnify_tex_      = nux::kInvalidTextureId;
    nux::TextureId search_close_tex_        = nux::kInvalidTextureId;
    std::vector<nux::TextureId> lens_textures_;
};

} // namespace unity::dash

#endif // UNITY_DASH_VIEW_H_
