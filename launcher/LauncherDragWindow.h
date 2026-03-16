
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
 */

#ifndef LAUNCHERDRAGWINDOW_H
#define LAUNCHERDRAGWINDOW_H

#include <functional>

#include "../Nux/BaseWindow.h"
#include "../NuxGraphics/GraphicsEngine.h"
#include <UnityCore/GLibSource.h>

#include "LauncherIcon.h"

namespace unity::launcher
{

class LauncherDragWindow : public nux::BaseWindow
{

    public:
    using Ptr                  = std::shared_ptr<LauncherDragWindow>;
    using DeferredIconRenderer = std::function<void(
        nux::GraphicsEngine &, std::shared_ptr<nux::IOpenGLBaseTexture> const &)>;

    LauncherDragWindow(unsigned size, DeferredIconRenderer const &);
    ~LauncherDragWindow() override;

    void SetAnimationTarget(int x, int y);
    void StartQuickAnimation();
    void StartSlowAnimation();

    [[nodiscard]] bool Animating() const;
    [[nodiscard]] bool Cancelled() const;

    nux::SimpleSignal<void()> anim_completed;
    nux::SimpleSignal<void()> drag_cancel_request;

    protected:
    void DrawContent(nux::GraphicsEngine &gfxContext, bool forceDraw) override;
    bool InspectKeyEvent(unsigned int event_type, unsigned int keysym,
                         const char *character) override;
    bool AcceptKeyNavFocus() override;
    [[nodiscard]] virtual bool DrawContentOnNuxLayer() const;

    private:
    void StartAnimation();
    bool OnAnimationTimeout();
    void CancelDrag();

    bool icon_rendered_{false};
    DeferredIconRenderer renderer_func_;

    float animation_speed_;
    bool cancelled_{false};
    std::shared_ptr<nux::IOpenGLBaseTexture> texture_;
    nux::Point2D<float> animation_target_;
    std::unique_ptr<Source> animation_timer_;
};

} // namespace unity::launcher

#endif // LAUNCHERDRAGWINDOW_H
