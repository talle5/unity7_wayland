/*
 * Copyright (C) 2011 Canonical Ltd
 *
 * This program is free software: you can redistribute it
 * and/or modify it under the terms of the GNU General
 * Public License version 3 as published by the Free
 * Software Foundation.
 *
 * This program is distributed in the hope that it will be
 * useful, but WITHOUT ANY WARRANTY; without even the
 * implied warranty of MERCHANTABILITY or FITNESS FOR A
 * PARTICULAR PURPOSE.  See the GNU General Public License
 * for more details.
 *
 * You should have received a copy of the GNU General Public
 * License along with this program.  If not, see
 * <http://www.gnu.org/licenses/>.
 *
 * Authored by: Jason Smith <jason.smith@canonical.com>
 */

#include "SwitcherView.h"

#include <algorithm>
#include <filesystem>

#include "nux/graphics/GraphicsEngine.h"

namespace unity::switcher {

namespace {

nux::TextureId LoadAsset(std::string const& dir, char const* name, int w = 0, int h = 0) {
    std::string const path = dir + "/" + name;
    if (!std::filesystem::exists(path)) {
        return nux::kInvalidTextureId;
    }
    return nux::TextureManager::Instance().Load(path, w, h, false);
}

}  // namespace

SwitcherView::SwitcherView(MockableBaseWindow* parent) : nux::View(), parent_(parent) {
    SetGeometry(nux::Geometry(0, 0, view_width_, view_height_));
}

SwitcherView::~SwitcherView() = default;

void SwitcherView::LoadTextures(std::string const& resources_dir) {
    bg_tex_ = LoadAsset(resources_dir, "switcher_background.png");
    tile_shadow_tex_ = LoadAsset(resources_dir, "launcher_icon_shadow_200.svg", 128, 128);
    tile_glow_tex_ = LoadAsset(resources_dir, "launcher_icon_glow_200.svg", 128, 128);
    tile_back_tex_ = LoadAsset(resources_dir, "launcher_icon_back_150.svg", 96, 96);
    tile_selected_tex_ = LoadAsset(resources_dir,
                                   "launcher_icon_selected_"
                                   "back_150.svg",
                                   96, 96);
    tile_edge_tex_ = LoadAsset(resources_dir, "launcher_icon_edge_150.svg", 96, 96);
    tile_shine_tex_ = LoadAsset(resources_dir, "launcher_icon_shine_150.svg", 96, 96);
    bfb_tex_ = LoadAsset(resources_dir, "launcher_bfb.png");
}

void SwitcherView::ReleaseTextures() {
    bg_tex_ = nux::kInvalidTextureId;
    tile_shadow_tex_ = nux::kInvalidTextureId;
    tile_glow_tex_ = nux::kInvalidTextureId;
    tile_back_tex_ = nux::kInvalidTextureId;
    tile_selected_tex_ = nux::kInvalidTextureId;
    tile_edge_tex_ = nux::kInvalidTextureId;
    tile_shine_tex_ = nux::kInvalidTextureId;
    bfb_tex_ = nux::kInvalidTextureId;
}

void SwitcherView::SetModel(SwitcherModel::Ptr model) {
    model_ = std::move(model);
    hovered_index_ = -1;
}

void SwitcherView::Resize(int width, int height) {
    view_width_ = std::max(1, width);
    view_height_ = std::max(1, height);
    SetGeometry(nux::Geometry(0, 0, view_width_, view_height_));
}

void SwitcherView::ComputeLayout(nux::Geometry& bg_geo,
                                 std::vector<nux::Geometry>& tile_geos) const {
    tile_geos.clear();
    if (!model_ || model_->Empty()) {
        bg_geo = nux::Geometry(0, 0, 0, 0);
        return;
    }

    int const count = static_cast<int>(model_->Size());
    int const max_bg_w = std::max(240, view_width_ - 96);
    int const avail_row_w = std::max(tile_size_, max_bg_w - padding_x_ * 2);
    int const needed_row_w = count * tile_size_ + (count - 1) * icon_spacing_;

    int effective_tile = tile_size_;
    int effective_spacing = icon_spacing_;
    if (needed_row_w > avail_row_w) {
        float const scale = static_cast<float>(avail_row_w) / static_cast<float>(needed_row_w);
        effective_tile = std::max(48, static_cast<int>(tile_size_ * scale));
        effective_spacing = std::max(6, static_cast<int>(icon_spacing_ * scale));
    }

    int const row_w = count * effective_tile + (count - 1) * effective_spacing;
    int const bg_w = std::max(row_w + padding_x_ * 2, 260);
    int const bg_h = padding_top_ + effective_tile + label_height_ + padding_bot_;
    int const bg_x = (view_width_ - bg_w) / 2;
    int const bg_y = (view_height_ - bg_h) / 2;

    bg_geo = nux::Geometry(bg_x, bg_y, bg_w, bg_h);

    int const row_x = bg_x + (bg_w - row_w) / 2;
    int const row_y = bg_y + padding_top_;

    tile_geos.reserve(static_cast<std::size_t>(count));
    for (int i = 0; i < count; ++i) {
        int const tx = row_x + i * (effective_tile + effective_spacing);
        tile_geos.emplace_back(tx, row_y, effective_tile, effective_tile);
    }
}

nux::Geometry SwitcherView::GetBackgroundGeometry() const {
    nux::Geometry bg_geo;
    std::vector<nux::Geometry> tile_geos;
    ComputeLayout(bg_geo, tile_geos);
    return bg_geo;
}

int SwitcherView::IconIndexAt(float x, float y) const {
    nux::Geometry bg_geo;
    std::vector<nux::Geometry> tile_geos;
    ComputeLayout(bg_geo, tile_geos);

    for (std::size_t i = 0; i < tile_geos.size(); ++i) {
        auto const& g = tile_geos[i];
        if (x >= static_cast<float>(g.x) && x <= static_cast<float>(g.x + g.width) &&
            y >= static_cast<float>(g.y) && y <= static_cast<float>(g.y + g.height)) {
            return static_cast<int>(i);
        }
    }
    return -1;
}

bool SwitcherView::HandleMouseMove(float x, float y) {
    int const hit = IconIndexAt(x, y);
    if (hit == hovered_index_) {
        return false;
    }
    hovered_index_ = hit;
    if (hit >= 0) {
        if (icon_hovered)
            icon_hovered(hit);
    }
    return true;
}

bool SwitcherView::HandleMouseLeave() {
    if (hovered_index_ == -1) {
        return false;
    }
    hovered_index_ = -1;
    return true;
}

bool SwitcherView::HandleMouseClick(float x, float y) {
    int const hit = IconIndexAt(x, y);
    if (hit >= 0) {
        if (icon_clicked)
            icon_clicked(hit);
        return true;
    }

    auto const bg = GetBackgroundGeometry();
    bool const inside_bg =
        x >= static_cast<float>(bg.x) && x <= static_cast<float>(bg.x + bg.width) &&
        y >= static_cast<float>(bg.y) && y <= static_cast<float>(bg.y + bg.height);
    if (!inside_bg) {
        if (request_cancel)
            request_cancel();
        return true;
    }
    return false;
}

bool SwitcherView::HandleScroll(double delta_y) {
    if (delta_y > 0.0) {
        if (request_next)
            request_next();
        return true;
    }
    if (delta_y < 0.0) {
        if (request_prev)
            request_prev();
        return true;
    }
    return false;
}

void SwitcherView::EnsureIconTexture(launcher::LauncherIcon::Ptr const& icon) {
    if (!icon || icon->IconTexture() || icon->TextureAttempted()) {
        return;
    }
    icon->SetTextureAttempted(true);

    if (icon->GetIconType() == launcher::IconType::HOME && bfb_tex_) {
        icon->SetIconTexture(bfb_tex_);
        return;
    }

    auto const& path = icon->GetIconPath();
    if (!path.empty() && std::filesystem::exists(path)) {
        auto const tex = nux::TextureManager::Instance().Load(path, 96, 96, false);
        if (tex) {
            icon->SetIconTexture(tex);
        }
    }
}

std::string SwitcherView::TruncateText(nux::GraphicsEngine& gfx_context, std::string const& text,
                                       float max_width) const {
    if (!gfx_context.IsFontLoaded() || text.empty() || max_width <= 8.0f) {
        return text;
    }
    if (gfx_context.MeasureTextWidth(text) <= max_width) {
        return text;
    }
    std::string out = text;
    while (out.size() > 3 && gfx_context.MeasureTextWidth(out + "...") > max_width) {
        out.pop_back();
    }
    return out + "...";
}

void SwitcherView::Draw(nux::GraphicsEngine& gfx_context, bool force_draw) {
    DrawContent(gfx_context, force_draw);
}

void SwitcherView::DrawContent(nux::GraphicsEngine& gfx_context, bool /*force_draw*/) {
    if (!model_ || model_->Empty()) {
        return;
    }

    nux::Geometry bg_geo;
    std::vector<nux::Geometry> tile_geos;
    ComputeLayout(bg_geo, tile_geos);

    if (bg_geo.width <= 0 || bg_geo.height <= 0) {
        return;
    }

    // 1. Subtle screen dim behind the switcher box
    gfx_context.QRP_Color(0, 0, view_width_, view_height_, nux::RGBA(0.0f, 0.0f, 0.0f, 0.22f));

    // 2. Soft drop shadow + translucent Unity 7
    // aubergine glass box
    gfx_context.QRP_RoundedRect(bg_geo.x + 2, bg_geo.y + 6, bg_geo.width, bg_geo.height, 10.0f,
                                nux::RGBA(0.0f, 0.0f, 0.0f, 0.42f));

    if (bg_tex_) {
        gfx_context.QRP_1Tex(bg_geo.x, bg_geo.y, bg_geo.width, bg_geo.height, bg_tex_,
                             nux::RGBA(0.18f, 0.07f, 0.16f, 0.72f));
    } else {
        gfx_context.QRP_BorderRect(bg_geo.x, bg_geo.y, bg_geo.width, bg_geo.height, 8.0f, 1.0f,
                                   nux::RGBA(0.14f, 0.05f, 0.12f, 0.74f),
                                   nux::RGBA(1.0f, 1.0f, 1.0f, 0.18f));
    }
    gfx_context.QRP_BorderRect(bg_geo.x, bg_geo.y, bg_geo.width, bg_geo.height, 8.0f, 1.0f,
                               nux::RGBA(0.0f, 0.0f, 0.0f, 0.0f),
                               nux::RGBA(1.0f, 1.0f, 1.0f, 0.20f));

    int const selected_idx = model_->SelectionIndex();

    // 3. Draw each application tile
    for (std::size_t i = 0; i < tile_geos.size(); ++i) {
        auto const icon = model_->at(i);
        if (!icon) {
            continue;
        }
        EnsureIconTexture(icon);

        auto const& g = tile_geos[i];
        bool const is_sel = (static_cast<int>(i) == selected_idx);
        bool const is_hovered = (static_cast<int>(i) == hovered_index_);

        // Shadow
        if (tile_shadow_tex_) {
            gfx_context.QRP_1Tex(g.x - 10, g.y - 10, g.width + 20, g.height + 20, tile_shadow_tex_,
                                 nux::RGBA(1.0f, 1.0f, 1.0f, is_sel ? 0.95f : 0.65f));
        }

        // Glow for selected / hovered item
        if ((is_sel || is_hovered) && tile_glow_tex_) {
            gfx_context.QRP_1Tex(g.x - 12, g.y - 12, g.width + 24, g.height + 24, tile_glow_tex_,
                                 nux::RGBA(1.0f, 1.0f, 1.0f, is_sel ? 0.92f : 0.55f));
        }

        // Tile background (selected highlight or
        // app-tinted squircle)
        nux::RGBA const base = icon->GetBgColor();
        float const boost = is_sel ? 0.16f : (is_hovered ? 0.08f : 0.0f);
        nux::RGBA const tint(std::min(1.0f, base.r + boost), std::min(1.0f, base.g + boost),
                             std::min(1.0f, base.b + boost), is_sel ? 1.0f : 0.90f);

        if (is_sel && tile_selected_tex_) {
            gfx_context.QRP_1Tex(g.x, g.y, g.width, g.height, tile_selected_tex_,
                                 nux::RGBA(1.0f, 1.0f, 1.0f, 0.98f));
        } else if (tile_back_tex_) {
            gfx_context.QRP_1Tex(g.x, g.y, g.width, g.height, tile_back_tex_, tint);
        } else {
            gfx_context.QRP_BorderRect(g.x, g.y, g.width, g.height, 8.0f, is_sel ? 2.0f : 1.0f,
                                       tint, nux::RGBA(1.0f, 1.0f, 1.0f, is_sel ? 0.85f : 0.25f));
        }

        // App icon or fallback short label
        int const pad = std::max(8, g.width / 7);
        if (auto const tex = icon->IconTexture()) {
            gfx_context.QRP_1Tex(g.x + pad, g.y + pad, g.width - pad * 2, g.height - pad * 2, tex,
                                 nux::RGBA(1.0f, 1.0f, 1.0f, is_sel ? 1.0f : 0.88f));
        } else if (gfx_context.IsFontLoaded() && !icon->GetShortLabel().empty()) {
            auto const& lbl = icon->GetShortLabel();
            float const tw = gfx_context.MeasureTextWidth(lbl);
            float const tx = static_cast<float>(g.x) + (static_cast<float>(g.width) - tw) * 0.5f;
            float const ty = static_cast<float>(g.y) +
                             (static_cast<float>(g.height) - gfx_context.GetFontHeight()) * 0.5f;
            gfx_context.DrawText(lbl, tx, ty + 1.0f, nux::RGBA(0.0f, 0.0f, 0.0f, 0.65f));
            gfx_context.DrawText(lbl, tx, ty, nux::RGBA(0.96f, 0.96f, 0.96f, 0.96f));
        }

        // Glass bevel edge & shine
        if (tile_edge_tex_) {
            gfx_context.QRP_1Tex(g.x, g.y, g.width, g.height, tile_edge_tex_,
                                 nux::RGBA(1.0f, 1.0f, 1.0f, is_sel ? 0.95f : 0.65f));
        }
        if (tile_shine_tex_) {
            gfx_context.QRP_1Tex(g.x, g.y, g.width, g.height, tile_shine_tex_,
                                 nux::RGBA(1.0f, 1.0f, 1.0f, is_sel ? 0.88f : 0.55f));
        }

        // Window count pips below the tile (up to
        // 3)
        int const win_count =
            static_cast<int>(std::min<std::size_t>(3, icon->GetWindowIds().size()));
        if (win_count > 1) {
            int const pip_w = 5;
            int const pip_g = 4;
            int const total = win_count * pip_w + (win_count - 1) * pip_g;
            int const startx = g.x + (g.width - total) / 2;
            int const pip_y = g.y + g.height + 5;
            for (int p = 0; p < win_count; ++p) {
                gfx_context.QRP_RoundedRect(startx + p * (pip_w + pip_g), pip_y, pip_w, pip_w, 2.5f,
                                            nux::RGBA(1.0f, 1.0f, 1.0f, is_sel ? 0.95f : 0.60f));
            }
        }
    }

    // 4. Selected application title centered at
    // bottom
    if (gfx_context.IsFontLoaded()) {
        if (auto const sel = model_->Selection()) {
            std::string title = sel->GetTooltipText();
            if (title.empty()) {
                title = sel->GetShortLabel();
            }
            std::string const label =
                TruncateText(gfx_context, title, static_cast<float>(bg_geo.width - 40));
            float const tw = gfx_context.MeasureTextWidth(label);
            float const tx =
                static_cast<float>(bg_geo.x) + (static_cast<float>(bg_geo.width) - tw) * 0.5f;
            float const ty = static_cast<float>(bg_geo.y + bg_geo.height - padding_bot_ - 18);
            gfx_context.DrawText(label, tx, ty + 1.0f, nux::RGBA(0.0f, 0.0f, 0.0f, 0.70f));
            gfx_context.DrawText(label, tx, ty, nux::RGBA(0.98f, 0.98f, 0.98f, 0.98f));
        }
    }
}

}  // namespace unity::switcher
