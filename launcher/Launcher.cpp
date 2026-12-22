/*
 * Copyright (C) 2010 Canonical Ltd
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
 *              Jay Taoko <jay.taoko@canonical.com>
 */

#include "Launcher.h"

#include "NuxGraphics/GraphicsEngine.h"

#include <algorithm>
#include <iostream>
#include <string>

namespace unity::launcher
{
namespace
{

constexpr int kPadding = 6;
constexpr int kSpaceBetweenIcons = 6;

} // namespace

Launcher::Launcher(MockableBaseWindow *parent)
    : parent_(parent),
      options_(std::make_shared<Options>())
{
}

Launcher::~Launcher()
{
    ReleaseTextures();
}

void Launcher::SetModel(LauncherModel::Ptr const &model)
{
    model_ = model;
    ApplyIconTextures();
    ComputeIconGeometries();
}

LauncherModel::Ptr Launcher::GetModel() const { return model_; }

void Launcher::SetOptions(Options::Ptr const &options)
{
    if (options) {
        options_ = options;
        ComputeIconGeometries();
    }
}

Options::Ptr Launcher::GetOptions() const { return options_; }

void Launcher::SetMonitor(int monitor) { monitor_ = monitor; }

int Launcher::GetMonitor() const { return monitor_; }

int Launcher::GetIconSize() const { return options_ ? options_->icon_size() : 48; }

int Launcher::GetTileSize() const { return options_ ? options_->tile_size() : 54; }

std::string Launcher::GetName() const { return "Launcher"; }

void Launcher::LoadTextures(std::string const &resources_dir)
{
    bfb_tex_ = nux::IOpenGLTexture2D::LoadFromFile(resources_dir + "/launcher_bfb.png");
    glow_tex_ = nux::IOpenGLTexture2D::LoadFromFile(resources_dir + "/launcher_icon_glow_62.png");

    std::cout << "[Unity-Launcher] Textures loaded: "
              << "launcher_bfb=" << (bfb_tex_ ? "OK" : "FALHA")
              << ", launcher_icon_glow_62=" << (glow_tex_ ? "OK" : "FALHA") << std::endl;

    ApplyIconTextures();
}

void Launcher::ReleaseTextures()
{
    if (model_) {
        for (auto const &icon : *model_) {
            if (icon && icon->GetIconType() == IconType::HOME) {
                icon->SetIconTexture(nullptr);
            }
        }
    }
    bfb_tex_.reset();
    glow_tex_.reset();
}

void Launcher::ApplyIconTextures()
{
    if (!model_ || !bfb_tex_) {
        return;
    }

    for (auto const &icon : *model_) {
        if (icon && icon->GetIconType() == IconType::HOME) {
            icon->SetIconTexture(bfb_tex_);
        }
    }
}

void Launcher::Resize(int width, int height)
{
    int const safe_w = width > 0 ? width : 64;
    int const safe_h = height > 0 ? height : 1;

    SetMinimumSize(safe_w, safe_h);
    SetMaximumSize(safe_w, safe_h);
    SetGeometry(nux::Geometry(0, 0, safe_w, safe_h));

    if (parent_) {
        parent_->SetGeometry(nux::Geometry(0, 0, safe_w, safe_h));
    }

    ComputeIconGeometries();
}

void Launcher::ComputeIconGeometries()
{
    if (!model_) {
        return;
    }

    nux::Geometry const &geo = GetGeometry();
    if (geo.width <= 0 || geo.height <= 0) {
        return;
    }

    int const tile_size = std::min(GetTileSize(), std::max(1, geo.width - 8));
    int const x = geo.x + (geo.width - tile_size) / 2;

    // Position bottom shelf icons (e.g. Trash) from the bottom edge upward
    int shelf_y = geo.y + geo.height - kPadding;
    for (auto it = model_->shelf_rbegin(); it != model_->shelf_rend(); ++it) {
        auto const &icon = *it;
        if (!icon || !icon->IsVisible()) {
            continue;
        }
        shelf_y -= tile_size;
        icon->SetGeometry(nux::Geometry(x, shelf_y, tile_size, tile_size));
        shelf_y -= kSpaceBetweenIcons;
    }

    // Count visible main icons to compress spacing when approaching the shelf
    int main_count = 0;
    for (auto it = model_->main_begin(); it != model_->main_end(); ++it) {
        if (*it && (*it)->IsVisible()) {
            ++main_count;
        }
    }

    int const available_height = std::max(0, shelf_y - (geo.y + kPadding));
    int step = tile_size + kSpaceBetweenIcons;
    if (main_count > 1) {
        int const needed_height = main_count * tile_size + (main_count - 1) * kSpaceBetweenIcons;
        if (needed_height > available_height && available_height > tile_size) {
            step = std::max(12, (available_height - tile_size) / (main_count - 1));
        }
    }

    int y = geo.y + kPadding;
    for (auto it = model_->main_begin(); it != model_->main_end(); ++it) {
        auto const &icon = *it;
        if (!icon || !icon->IsVisible()) {
            continue;
        }
        icon->SetGeometry(nux::Geometry(x, y, tile_size, tile_size));
        y += step;
    }
}

void Launcher::Draw(nux::GraphicsEngine &GfxContext, bool /*force_draw*/)
{
    nux::Geometry const &geo = GetGeometry();
    if (geo.width <= 0 || geo.height <= 0) {
        return;
    }

    GfxContext.PushClippingRectangle(geo);

    nux::RGBA bg = options_ ? options_->background_color()
                            : nux::RGBA(95.0f / 255.0f, 18.0f / 255.0f, 45.0f / 255.0f, 1.0f);
    bg.a = options_ ? options_->background_alpha() : 0.6667f;

    GfxContext.QRP_Color(geo.x, geo.y, geo.width, geo.height, bg);

    // Subtle right-edge hairline matching Unity 7 Launcher
    GfxContext.QRP_Color(geo.x + geo.width - 1, geo.y, 1, geo.height,
                         nux::RGBA(1.0f, 1.0f, 1.0f, 0.12f));

    GfxContext.PopClippingRectangle();
}

void Launcher::DrawContent(nux::GraphicsEngine &GfxContext, bool force_draw)
{
    nux::Geometry const &geo = GetGeometry();
    if (geo.width <= 0 || geo.height <= 0) {
        return;
    }

    ComputeIconGeometries();

    GfxContext.PushClippingRectangle(geo);

    if (model_) {
        for (auto const &icon : *model_) {
            if (icon && icon->IsVisible()) {
                icon->Draw(GfxContext, glow_tex_.get());
            }
        }
    }

    nux::View::DrawContent(GfxContext, force_draw);
    GfxContext.PopClippingRectangle();
}

bool Launcher::HandleMouseMove(float x, float y)
{
    if (!model_) {
        return false;
    }

    nux::Point2D<float> const pos(x, y);
    bool changed = false;

    for (auto const &icon : *model_) {
        if (!icon || !icon->IsVisible()) {
            continue;
        }
        auto const &g = icon->GetGeometry();
        bool const hit = pos.x >= static_cast<float>(g.x)
            && pos.x <= static_cast<float>(g.x + g.width)
            && pos.y >= static_cast<float>(g.y)
            && pos.y <= static_cast<float>(g.y + g.height);

        if (icon->IsHovered() != hit) {
            icon->SetHovered(hit);
            changed = true;
        }
    }

    return changed;
}

bool Launcher::HandleMouseLeave()
{
    if (!model_) {
        return false;
    }

    bool changed = false;
    for (auto const &icon : *model_) {
        if (icon && icon->IsHovered()) {
            icon->SetHovered(false);
            changed = true;
        }
    }
    return changed;
}

bool Launcher::HandleMouseClick(float x, float y)
{
    if (!model_) {
        return false;
    }

    for (auto const &icon : *model_) {
        if (!icon || !icon->IsVisible()) {
            continue;
        }
        auto const &g = icon->GetGeometry();
        bool const hit = x >= static_cast<float>(g.x)
            && x <= static_cast<float>(g.x + g.width)
            && y >= static_cast<float>(g.y)
            && y <= static_cast<float>(g.y + g.height);

        if (hit) {
            icon->Activate();
            if (icon->GetIconType() == IconType::HOME) {
                bfb_clicked.emit();
            }
            return true;
        }
    }

    return false;
}

} // namespace unity::launcher
