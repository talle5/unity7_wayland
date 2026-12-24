/*
 * Copyright (C) 2010-2012 Canonical Ltd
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
 */

#ifndef LAUNCHERICON_H
#define LAUNCHERICON_H

#include "NuxCore/Math/Point.h"
#include "NuxCore/ModernSignals.h"
#include "NuxCore/Rect.h"
#include "NuxCore/color/Color.h"
#include "NuxGraphics/GraphicsEngine.h"
#include "NuxGraphics/TextureManager.h"

#include <algorithm>
#include <cstdint>
#include <iostream>
#include <memory>
#include <string>
#include <utility>
#include <vector>

namespace unity::launcher
{

enum class IconType {
    NONE,
    BEGIN,
    HOME,
    HUD,
    FAVORITE,
    APPLICATION,
    EXPO,
    DESKTOP,
    PLACE,
    DEVICE,
    SPACER,
    TRASH,
    END
};

struct LauncherThemeTextures {
    nux::TextureId shadow    = nux::kInvalidTextureId;
    nux::TextureId back      = nux::kInvalidTextureId;
    nux::TextureId edge      = nux::kInvalidTextureId;
    nux::TextureId shine     = nux::kInvalidTextureId;
    nux::TextureId glow      = nux::kInvalidTextureId;
    nux::TextureId arrow_ltr = nux::kInvalidTextureId;
    nux::TextureId pip_ltr   = nux::kInvalidTextureId;

    void Reset()
    {
        shadow    = nux::kInvalidTextureId;
        back      = nux::kInvalidTextureId;
        edge      = nux::kInvalidTextureId;
        shine     = nux::kInvalidTextureId;
        glow      = nux::kInvalidTextureId;
        arrow_ltr = nux::kInvalidTextureId;
        pip_ltr   = nux::kInvalidTextureId;
    }
};

class LauncherIcon
{
    public:
    using Ptr = std::shared_ptr<LauncherIcon>;

    enum class Position { BEGIN, FLOATING, END };

    LauncherIcon(IconType type = IconType::APPLICATION, std::string tooltip = "",
                 std::string short_label = "",
                 nux::RGBA bg_color      = nux::RGBA(0.24f, 0.20f, 0.26f, 0.92f),
                 Position pos = Position::FLOATING, int sort_priority = 0)
        : icon_type_(type), sort_priority_(sort_priority), position_(pos),
          tooltip_text_(std::move(tooltip)), short_label_(std::move(short_label)),
          bg_color_(bg_color)
    {
    }

    virtual ~LauncherIcon() = default;

    [[nodiscard]] Position GetPosition() const { return position_; }
    void SetPosition(Position pos) { position_ = pos; }

    [[nodiscard]] bool IsRemoved() const { return removed_; }
    void SetRemoved(bool r) { removed_ = r; }

    [[nodiscard]] IconType GetIconType() const { return icon_type_; }
    void SetIconType(IconType type) { icon_type_ = type; }

    [[nodiscard]] int SortPriority() const { return sort_priority_; }
    void SetSortPriority(int priority) { sort_priority_ = priority; }

    [[nodiscard]] bool IsVisible() const { return visible_; }
    void SetVisible(bool v) { visible_ = v; }

    [[nodiscard]] bool IsRunning() const { return running_; }
    void SetRunning(bool r) { running_ = r; }

    [[nodiscard]] bool IsActive() const { return active_; }
    void SetActive(bool a) { active_ = a; }

    [[nodiscard]] std::string const &GetTooltipText() const { return tooltip_text_; }
    void SetTooltipText(std::string const &text) { tooltip_text_ = text; }

    [[nodiscard]] bool IsHovered() const { return hovered_; }
    void SetHovered(bool h) { hovered_ = h; }

    void SetGeometry(nux::Geometry const &geo)
    {
        geometry_ = geo;
        center_   = nux::Point2D<float>(
            static_cast<float>(geo.x) + static_cast<float>(geo.width) * 0.5f,
            static_cast<float>(geo.y) + static_cast<float>(geo.height) * 0.5f);
    }

    [[nodiscard]] nux::Geometry const &GetGeometry() const { return geometry_; }

    void SetCenter(nux::Point2D<float> const &c) { center_ = c; }
    [[nodiscard]] nux::Point2D<float> const &Center() const { return center_; }
    void SaveCenter() { saved_center_ = center_; }

    void SetBackgroundColor(nux::RGBA const &c) { bg_color_ = c; }
    [[nodiscard]] nux::RGBA const &BackgroundColor() const { return bg_color_; }

    void SetShortLabel(std::string const &lbl) { short_label_ = lbl; }
    [[nodiscard]] std::string const &ShortLabel() const { return short_label_; }

    void SetIconPath(std::string const &path)
    {
        if (icon_path_ != path) {
            icon_path_         = path;
            texture_attempted_ = false;
        }
    }
    [[nodiscard]] std::string const &GetIconPath() const { return icon_path_; }

    void SetIconTexture(nux::TextureId tex)
    {
        if (!tex) {
            texture_attempted_ = false;
        }
        icon_tex_ = tex;
    }

    [[nodiscard]] nux::TextureId IconTexture() const { return icon_tex_; }

    [[nodiscard]] bool TextureAttempted() const { return texture_attempted_; }
    void SetTextureAttempted(bool attempted) { texture_attempted_ = attempted; }

    void SetAppId(std::string const &app_id) { app_id_ = app_id; }
    [[nodiscard]] std::string const &GetAppId() const { return app_id_; }

    void SetExecCommand(std::string const &exec_cmd) { exec_cmd_ = exec_cmd; }
    [[nodiscard]] std::string const &GetExecCommand() const { return exec_cmd_; }

    void SetWindowIds(std::vector<uint64_t> ids) { window_ids_ = std::move(ids); }
    [[nodiscard]] std::vector<uint64_t> const &GetWindowIds() const { return window_ids_; }

    void SetPinned(bool pinned) { pinned_ = pinned; }
    [[nodiscard]] bool IsPinned() const { return pinned_; }

    virtual void Activate()
    {
        std::cout << "[Unity-Launcher] Activate icon: " << tooltip_text_ << std::endl;
        activate_signal.emit();
    }

    virtual void Draw(nux::GraphicsEngine &GfxContext, LauncherThemeTextures const &theme)
    {
        auto const &geo = geometry_;
        if (geo.width <= 0 || geo.height <= 0) {
            return;
        }

        bool const is_bfb = (icon_type_ == IconType::HOME);
        float const boost = hovered_ ? 0.12f : 0.0f;
        nux::RGBA const tint(std::min(1.0f, bg_color_.r + boost),
                             std::min(1.0f, bg_color_.g + boost),
                             std::min(1.0f, bg_color_.b + boost), hovered_ ? 1.0f : bg_color_.a);

        // 1. Soft external shadow
        if (theme.shadow) {
            GfxContext.QRP_1Tex(geo.x - 4, geo.y - 4, geo.width + 8, geo.height + 8, theme.shadow,
                                nux::RGBA(1.0f, 1.0f, 1.0f, 0.85f));
        }

        // 2. Hover / active outer glow
        if ((hovered_ || active_) && theme.glow) {
            GfxContext.QRP_1Tex(geo.x - 5, geo.y - 5, geo.width + 10, geo.height + 10, theme.glow,
                                nux::RGBA(1.0f, 1.0f, 1.0f, hovered_ ? 0.72f : 0.42f));
        }

        // 3. Tinted Unity 7 squircle tile background
        if (theme.back) {
            GfxContext.QRP_1Tex(geo.x, geo.y, geo.width, geo.height, theme.back, tint);
        } else {
            GfxContext.QRP_BorderRect(geo.x, geo.y, geo.width, geo.height, 4.0f, 1.0f, tint,
                                      nux::RGBA(1.0f, 1.0f, 1.0f, hovered_ ? 0.50f : 0.20f));
        }

        // 4. App icon (or fallback label/ring)
        if (icon_tex_) {
            int const pad = is_bfb ? 5 : 7;
            GfxContext.QRP_1Tex(geo.x + pad, geo.y + pad, geo.width - pad * 2,
                                geo.height - pad * 2, icon_tex_);
        } else if (is_bfb) {
            GfxContext.QRP_BorderRect(geo.x + 12, geo.y + 12, geo.width - 24, geo.height - 24,
                                      static_cast<float>(geo.width - 24) * 0.5f, 3.0f,
                                      nux::RGBA(0.0f, 0.0f, 0.0f, 0.0f),
                                      nux::RGBA(1.0f, 1.0f, 1.0f, 0.92f));
        } else if (GfxContext.IsFontLoaded() && !short_label_.empty()) {
            float const tw = GfxContext.MeasureTextWidth(short_label_);
            float const tx
                = static_cast<float>(geo.x) + (static_cast<float>(geo.width) - tw) * 0.5f;
            float const ty
                = static_cast<float>(geo.y)
                  + (static_cast<float>(geo.height) - GfxContext.GetFontHeight()) * 0.5f;
            GfxContext.DrawText(short_label_, tx, ty + 1.0f, nux::RGBA(0.0f, 0.0f, 0.0f, 0.60f));
            GfxContext.DrawText(short_label_, tx, ty, nux::RGBA(0.95f, 0.95f, 0.95f, 0.95f));
        }

        // 5. Glass bevel edge + iconic diagonal gloss shine
        if (theme.edge) {
            GfxContext.QRP_1Tex(geo.x, geo.y, geo.width, geo.height, theme.edge,
                                nux::RGBA(1.0f, 1.0f, 1.0f, hovered_ ? 0.95f : 0.72f));
        }
        if (theme.shine) {
            GfxContext.QRP_1Tex(geo.x, geo.y, geo.width, geo.height, theme.shine,
                                nux::RGBA(1.0f, 1.0f, 1.0f, hovered_ ? 0.92f : 0.65f));
        }

        // 6. Authentic Unity 7 white left-edge indicators
        if (running_) {
            nux::TextureId const indicator_tex = active_ ? theme.arrow_ltr : theme.pip_ltr;
            int const ind_h                    = 19;
            int const ind_w                    = 10;
            int const ind_y                    = geo.y + (geo.height - ind_h) / 2;
            if (indicator_tex) {
                GfxContext.QRP_1Tex(0, ind_y, ind_w, ind_h, indicator_tex,
                                    nux::RGBA(1.0f, 1.0f, 1.0f, 0.96f));
            } else {
                GfxContext.QRP_RoundedRect(1, geo.y + (geo.height / 2) - 4, 4, 8, 2.0f,
                                           nux::RGBA(1.0f, 1.0f, 1.0f, 0.96f));
            }
        }

        if (active_) {
            GfxContext.QRP_RoundedRect(geo.x + geo.width + 2, geo.y + (geo.height / 2) - 3, 3, 6,
                                       1.5f, nux::RGBA(1.0f, 1.0f, 1.0f, 0.90f));
        }
    }

    nux::Signal<void()> activate_signal;

    private:
    IconType icon_type_ = IconType::APPLICATION;
    int sort_priority_  = 0;
    Position position_  = Position::FLOATING;
    bool removed_       = false;
    bool visible_       = true;
    bool running_       = false;
    bool active_        = false;
    bool hovered_       = false;
    std::string tooltip_text_;
    std::string short_label_;
    std::string icon_path_;
    std::string app_id_;
    std::string exec_cmd_;
    std::vector<uint64_t> window_ids_;
    bool pinned_            = false;
    bool texture_attempted_ = false;
    nux::RGBA bg_color_;
    nux::Geometry geometry_;
    nux::Point2D<float> center_{};
    nux::Point2D<float> saved_center_{};
    nux::TextureId icon_tex_ = nux::kInvalidTextureId;
};

} // namespace unity::launcher

#endif // LAUNCHERICON_H
