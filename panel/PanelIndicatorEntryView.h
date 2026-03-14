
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
 *
 * Authored by: Neil Jagdish Patel <neil.patel@canonical.com>
 *              Marco Trevisan (Treviño) <3v1n0@ubuntu.com>
 */

#ifndef PANEL_INDICATOR_OBJECT_ENTRY_VIEW_H
#define PANEL_INDICATOR_OBJECT_ENTRY_VIEW_H

#include "../Nux/TextureArea.h"
#include "../Nux/View.h"

#include "../NuxGraphics/GraphicsEngine.h"

#include <UnityCore/GLibWrapper.h>
#include <UnityCore/IndicatorEntry.h>

#include <gtkmm-4.0/gtkmm.h>

#include "unity-shared/EMConverter.h"
#include "unity-shared/Introspectable.h"

namespace unity
{
class PanelIndicatorEntryView : public nux::TextureArea, public debug::Introspectable
{
    public:
    enum IndicatorEntryType { INDICATOR, MENU, DROP_DOWN, OTHER };

    using Ptr = std::shared_ptr<PanelIndicatorEntryView>;

    PanelIndicatorEntryView(indicator::Entry::Ptr const &proxy, int padding = 5,
                            IndicatorEntryType type = INDICATOR);

    [[nodiscard]] IndicatorEntryType GetType() const;
    [[nodiscard]] indicator::Entry::Ptr const &GetEntry() const { return proxy_; }
    [[nodiscard]] std::string GetEntryID() const;
    [[nodiscard]] int GetEntryPriority() const;

    [[nodiscard]] std::string GetLabel() const;
    [[nodiscard]] bool IsLabelVisible() const;
    [[nodiscard]] bool IsLabelSensitive() const;

    [[nodiscard]] bool IsIconVisible() const;
    [[nodiscard]] bool IsIconSensitive() const;

    void Activate(int button = 1);
    void Unactivate();

    void GetGeometryForSync(indicator::EntryLocationMap &locations);

    [[nodiscard]] bool GetShowNow() const;
    [[nodiscard]] bool IsSensitive() const;
    [[nodiscard]] bool IsActive() const;
    bool IsVisible();

    void SetDisabled(bool disabled);
    bool IsDisabled();

    void SetOpacity(double alpha);
    double GetOpacity();

    void SetFocusedState(bool focused);
    [[nodiscard]] bool IsFocused() const;

    void OverlayShown();
    void OverlayHidden();

    virtual void SetMonitor(int monitor);

    nux::SimpleSignal<void(PanelIndicatorEntryView *(bool))> active_changed;
    nux::SimpleSignal<void(PanelIndicatorEntryView *)> refreshed;
    nux::SimpleSignal<void(bool)> show_now_changed;

    protected:
    [[nodiscard]] std::string GetName() const;
    void AddProperties(debug::IntrospectionData &);

    void Draw(nux::GraphicsEngine &GfxContext, bool force_draw) override;
    virtual void DrawEntryContent(cairo_t *cr, unsigned int width, unsigned int height,
                                  glib::Object<GdkPixbuf> const &pixbuf, bool scalable,
                                  glib::Object<PangoLayout> const &layout);

    void Refresh();
    void SetActiveState(bool active, int button);
    virtual void ShowMenu(int button = 1);

    indicator::Entry::Ptr proxy_;

    private:
    void OnMouseDown(int x, int y, long button_flags, long key_flags);
    void OnMouseUp(int x, int y, long button_flags, long key_flags);
    void OnMouseWheel(int x, int y, int delta, unsigned long mouse_state, unsigned long key_state);
    void OnActiveChanged(bool is_active);

    glib::Object<GdkPixbuf> MakePixbuf(int size);

    IndicatorEntryType type_;
    std::shared_ptr<nux::IOpenGLBaseTexture> entry_texture_;
    nux::Geometry cached_geo_;
    int monitor_;
    double opacity_;
    bool draw_active_;
    bool overlay_showing_;
    bool disabled_;
    bool focused_;
    int padding_;

    EMConverter::Ptr cv_;
};

}

#endif // PANEL_INDICATOR_OBJECT_ENTRY_VIEW_H
