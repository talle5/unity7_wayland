
/*
 * Copyright (C) 2012-2013 Canonical Ltd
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
 *              Marco Trevisan <marco.trevisan@canonical.com>
 */

#ifndef UNITYWINDOWVIEW_H
#define UNITYWINDOWVIEW_H

#include "unity-shared/BackgroundEffectHelper.h"
#include "unity-shared/IconTexture.h"

#include "Introspectable.h"
#include "UnityWindowStyle.h"
#include <sigc++/sigc++.h>

#include "../NuxCore/ModernSignals.h"

namespace unity
{
namespace ui
{

class UnityWindowView : public debug::Introspectable, public nux::View
{

    public:
    nux::Property<bool> live_background;
    nux::Property<nux::RGBA> background_color;
    nux::Property<UnityWindowStyle::Ptr> style;
    nux::Property<bool> closable;
    nux::Property<int> monitor;
    nux::Property<double> scale;

    UnityWindowView(NUX_FILE_LINE_PROTO);
    virtual ~UnityWindowView();

    bool SetLayout(nux::Layout *layout) override;
    nux::Layout *GetLayout() override;

    std::shared_ptr<nux::InputArea> GetBoundingArea();

    nux::SimpleSignal<void()> request_close;

    protected:
    void Draw(nux::GraphicsEngine &GfxContext, bool force_draw);
    nux::Area *FindAreaUnderMouse(const nux::Point2D<float> &mouse_position,
                                  nux::NuxEventType event_type);
    nux::Area *FindKeyFocusArea(unsigned etype, unsigned long key_code, unsigned long modifiers);

    virtual void PreDraw(nux::GraphicsEngine &GfxContext, bool force_draw) {};
    virtual void DrawOverlay(nux::GraphicsEngine &GfxContext, bool force_draw,
                             nux::Geometry const &clip) = 0;
    nux::Geometry GetInternalBackground();
    virtual nux::Geometry GetBackgroundGeometry() = 0;
    virtual nux::Geometry GetBlurredBackgroundGeometry();
    void SetBackgroundHelperGeometryGetter(BackgroundEffectHelper::GeometryGetterFunc const &);

    void ReloadCloseButtonTexture();

    // Introspectable methods
    std::string GetName() const;
    void AddProperties(debug::IntrospectionData &);

    private:
    friend class TestUnityWindowView;

    void OnDPIChanged();
    void OnClosableChanged(bool closable);
    void OnThemeChanged(std::string const &);
    void DrawBackground(nux::GraphicsEngine &GfxContext, nux::Geometry const &geo);

    nux::Layout *internal_layout_;
    BackgroundEffectHelper bg_helper_;
    std::shared_ptr<nux::InputArea> bounding_area_;
    std::shared_ptr<IconTexture> close_button_;
    std::shared_ptr<nux::IOpenGLBaseTexture> bg_texture_;
};

}
}

#endif
