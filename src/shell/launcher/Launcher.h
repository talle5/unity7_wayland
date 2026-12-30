/*
 * Copyright (C) 2010 Canonical Ltd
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
 *              Jay Taoko <jay.taoko@canonical.com>
 */

#ifndef UNITY_LAUNCHER_H
#define UNITY_LAUNCHER_H

#include "LauncherIcon.h"
#include "LauncherModel.h"
#include "LauncherOptions.h"
#include "nux/core/BaseWindow.h"
#include "nux/core/View.h"
#include "nux/graphics/TextureManager.h"

namespace unity::launcher {

class Launcher : public nux::View {
public:
    explicit Launcher(nux::BaseWindow* parent = nullptr);
    ~Launcher() override;

    Launcher(Launcher const&) = delete;
    Launcher& operator=(Launcher const&) = delete;

    void SetModel(LauncherModel::Ptr const& model);
    [[nodiscard]] LauncherModel::Ptr GetModel() const;

    void SetOptions(Options::Ptr const& options);

    void LoadTextures(std::string const& resources_dir) override;
    void ReleaseTextures() override;

    void Resize(int width, int height) override;

    bool HandleMouseMove(float x, float y) override;
    bool HandleMouseLeave() override;
    bool HandleMouseClick(float x, float y) override;
    bool HandleRightClick(float x, float y) override;

    [[nodiscard]] int GetTileSize() const;
    static constexpr char const* kName = "Launcher";

    std::function<void()> bfb_clicked;
    std::function<void(LauncherIcon::Ptr const&)> icon_activated;
    std::function<void(LauncherIcon::Ptr const&, float anchor_y)> icon_right_clicked;

protected:
    void Draw(nux::GraphicsEngine& GfxContext, bool force_draw) override;
    void DrawContent(nux::GraphicsEngine& GfxContext, bool force_draw) override;

private:
    void ComputeIconGeometries();
    void ApplyIconTextures();

    nux::BaseWindow* parent_ = nullptr;
    LauncherModel::Ptr model_;
    Options::Ptr options_;

    LauncherThemeTextures theme_;
    nux::TextureId bfb_tex_ = nux::kInvalidTextureId;
    nux::TextureId sheen_tex_ = nux::kInvalidTextureId;
    nux::TextureId noise_tex_ = nux::kInvalidTextureId;
};

}  // namespace unity::launcher

#endif  // UNITY_LAUNCHER_H
