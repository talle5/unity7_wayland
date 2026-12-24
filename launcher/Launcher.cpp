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

constexpr int kPadding           = 6;
constexpr int kSpaceBetweenIcons = 6;

} // namespace

Launcher::Launcher(MockableBaseWindow *parent)
    : parent_(parent), options_(std::make_shared<Options>())
{
}

Launcher::~Launcher() { ReleaseTextures(); }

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
    // Official Unity 7 SVG layers rasterized via lunasvg
    theme_.shadow = nux::IOpenGLTexture2D::LoadFromFile(
        resources_dir + "/launcher_icon_shadow_62.svg", 62, 62);
    theme_.back = nux::IOpenGLTexture2D::LoadFromFile(resources_dir + "/launcher_icon_back_54.svg",
                                                      54, 54);
    theme_.edge = nux::IOpenGLTexture2D::LoadFromFile(resources_dir + "/launcher_icon_edge_54.svg",
                                                      54, 54);
    theme_.shine = nux::IOpenGLTexture2D::LoadFromFile(
        resources_dir + "/launcher_icon_shine_54.svg", 54, 54);
    theme_.arrow_ltr = nux::IOpenGLTexture2D::LoadFromFile(
        resources_dir + "/launcher_arrow_ltr_19.svg", 19, 19);
    theme_.pip_ltr
        = nux::IOpenGLTexture2D::LoadFromFile(resources_dir + "/launcher_pip_ltr_19.svg", 19, 19);

    // Official Unity 7 PNG textures
    theme_.glow
        = nux::IOpenGLTexture2D::LoadFromFile(resources_dir + "/launcher_icon_glow_62.png");
    bfb_tex_   = nux::IOpenGLTexture2D::LoadFromFile(resources_dir + "/launcher_bfb.png");
    sheen_tex_ = nux::IOpenGLTexture2D::LoadFromFile(resources_dir + "/dash_sheen.png");
    noise_tex_ = nux::IOpenGLTexture2D::LoadFromFile(resources_dir + "/dash_noise.png");
    if (noise_tex_) {
        noise_tex_->SetWrap(GL_REPEAT, GL_REPEAT);
    }

    std::cout << "[Unity-Launcher] Unity 7 theme textures loaded ("
              << "shadow=" << (theme_.shadow ? "OK" : "FALHA")
              << ", back=" << (theme_.back ? "OK" : "FALHA")
              << ", edge=" << (theme_.edge ? "OK" : "FALHA")
              << ", shine=" << (theme_.shine ? "OK" : "FALHA")
              << ", glow=" << (theme_.glow ? "OK" : "FALHA")
              << ", arrow_ltr=" << (theme_.arrow_ltr ? "OK" : "FALHA")
              << ", pip_ltr=" << (theme_.pip_ltr ? "OK" : "FALHA")
              << ", bfb=" << (bfb_tex_ ? "OK" : "FALHA")
              << ", sheen=" << (sheen_tex_ ? "OK" : "FALHA")
              << ", noise=" << (noise_tex_ ? "OK" : "FALHA") << ")" << std::endl;

    ApplyIconTextures();
}

void Launcher::ReleaseTextures()
{
    if (model_) {
        for (auto const &icon : *model_) {
            if (icon) {
                icon->SetIconTexture(nullptr);
            }
        }
    }
    theme_.Reset();
    bfb_tex_.reset();
    sheen_tex_.reset();
    noise_tex_.reset();
}

void Launcher::ApplyIconTextures()
{
    if (!model_ || !bfb_tex_) {
        return;
    }

    int app_icons_ok    = 0;
    int app_icons_total = 0;

    for (auto const &icon : *model_) {
        if (!icon) {
            continue;
        }
        if (icon->GetIconType() == IconType::HOME) {
            icon->SetIconTexture(bfb_tex_);
        } else if (!icon->GetIconPath().empty()) {
            ++app_icons_total;
            auto tex = nux::IOpenGLTexture2D::LoadFromFile(icon->GetIconPath(), 48, 48);
            if (tex) {
                ++app_icons_ok;
            }
            icon->SetIconTexture(tex);
        }
    }

    if (app_icons_total > 0) {
        std::cout << "[Unity-Launcher] App icons loaded: " << app_icons_ok << "/"
                  << app_icons_total << std::endl;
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
    int const x         = geo.x + (geo.width - tile_size) / 2;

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
    int step                   = tile_size + kSpaceBetweenIcons;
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

    float const base_alpha = options_ ? options_->background_alpha() : 0.6667f;
    float const alpha      = std::clamp(base_alpha + 0.14f, 0.55f, 0.92f);

    // Classic Unity 7 translucent aubergine vertical gradient
    nux::RGBA const top_bg(0.20f, 0.06f, 0.15f, alpha);
    nux::RGBA const bot_bg(0.10f, 0.03f, 0.08f, std::min(1.0f, alpha + 0.08f));
    GfxContext.QRP_ColorGradientV(geo.x, geo.y, geo.width, geo.height, top_bg, bot_bg);

    // Subtle frosted noise grain
    if (noise_tex_) {
        GfxContext.QRP_1TexTiled(geo.x, geo.y, geo.width, geo.height, noise_tex_.get(),
                                 nux::RGBA(1.0f, 1.0f, 1.0f, 0.07f));
    }

    // Classic diagonal sheen across the upper Launcher bar
    if (sheen_tex_) {
        int const sheen_h = std::min(geo.height, sheen_tex_->GetHeight());
        GfxContext.QRP_1Tex(geo.x, geo.y, geo.width, sheen_h, sheen_tex_.get(),
                            nux::RGBA(1.0f, 1.0f, 1.0f, 0.20f));
    }

    // Authentic Unity 7 double right border: inner highlight + outer shadow
    GfxContext.QRP_Color(geo.x + geo.width - 2, geo.y, 1, geo.height,
                         nux::RGBA(1.0f, 1.0f, 1.0f, 0.14f));
    GfxContext.QRP_Color(geo.x + geo.width - 1, geo.y, 1, geo.height,
                         nux::RGBA(0.0f, 0.0f, 0.0f, 0.45f));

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
                if (icon->GetIconType() != IconType::HOME && !icon->IconTexture()
                    && !icon->TextureAttempted() && !icon->GetIconPath().empty()) {
                    icon->SetTextureAttempted(true);
                    icon->SetIconTexture(
                        nux::IOpenGLTexture2D::LoadFromFile(icon->GetIconPath(), 48, 48));
                }
                icon->Draw(GfxContext, theme_);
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
        bool const hit
            = pos.x >= static_cast<float>(g.x) && pos.x <= static_cast<float>(g.x + g.width)
              && pos.y >= static_cast<float>(g.y) && pos.y <= static_cast<float>(g.y + g.height);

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
        auto const &g  = icon->GetGeometry();
        bool const hit = x >= static_cast<float>(g.x) && x <= static_cast<float>(g.x + g.width)
                         && y >= static_cast<float>(g.y)
                         && y <= static_cast<float>(g.y + g.height);

        if (hit) {
            icon->Activate();
            if (icon->GetIconType() == IconType::HOME) {
                bfb_clicked.emit();
            } else {
                icon_activated.emit(icon);
            }
            return true;
        }
    }

    return false;
}

} // namespace unity::launcher
