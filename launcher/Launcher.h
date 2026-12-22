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

#ifndef UNITY_LAUNCHER_H
#define UNITY_LAUNCHER_H

#include "LauncherIcon.h"
#include "LauncherModel.h"
#include "LauncherOptions.h"
#include "Nux/View.h"
#include "NuxCore/ModernSignals.h"
#include "NuxGraphics/IOpenGLTexture.h"
#include "unity-shared/MockableBaseWindow.h"

#include <memory>
#include <string>

namespace unity::launcher
{

class Launcher : public nux::View
{
public:
    explicit Launcher(MockableBaseWindow *parent = nullptr);
    ~Launcher() override;

    Launcher(Launcher const &) = delete;
    Launcher &operator=(Launcher const &) = delete;

    void SetModel(LauncherModel::Ptr const &model);
    [[nodiscard]] LauncherModel::Ptr GetModel() const;

    void SetOptions(Options::Ptr const &options);
    [[nodiscard]] Options::Ptr GetOptions() const;

    void SetMonitor(int monitor);
    [[nodiscard]] int GetMonitor() const;

    void LoadTextures(std::string const &resources_dir);
    void ReleaseTextures();

    void Resize(int width, int height);

    bool HandleMouseMove(float x, float y);
    bool HandleMouseLeave();
    bool HandleMouseClick(float x, float y);

    [[nodiscard]] int GetIconSize() const;
    [[nodiscard]] int GetTileSize() const;
    [[nodiscard]] std::string GetName() const;

    nux::Signal<void()> bfb_clicked;
    nux::Signal<void(LauncherIcon::Ptr const &)> icon_activated;

protected:
    void Draw(nux::GraphicsEngine &GfxContext, bool force_draw) override;
    void DrawContent(nux::GraphicsEngine &GfxContext, bool force_draw) override;

private:
    void ComputeIconGeometries();
    void ApplyIconTextures();

    MockableBaseWindow *parent_ = nullptr;
    LauncherModel::Ptr model_;
    Options::Ptr options_;
    int monitor_ = 0;

    LauncherThemeTextures theme_;
    std::shared_ptr<nux::IOpenGLTexture2D> bfb_tex_;
    std::shared_ptr<nux::IOpenGLTexture2D> sheen_tex_;
    std::shared_ptr<nux::IOpenGLTexture2D> noise_tex_;
};

} // namespace unity::launcher

#endif // UNITY_LAUNCHER_H
