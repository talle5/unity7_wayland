
/*
 * Copyright (C) 2011 Canonical Ltd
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
 * Authored by: Gordon Allott <gord.allott@canonical.com>
 */

#ifndef UNITYSHELL_PLACES_GROUP_H
#define UNITYSHELL_PLACES_GROUP_H

#include "../Nux/HLayout.h"
#include "../Nux/TextureArea.h"
#include "../Nux/VLayout.h"
#include "../Nux/View.h"



#include "unity-shared/DashStyleInterface.h"
#include "unity-shared/IconTexture.h"
#include "unity-shared/Introspectable.h"
#include "unity-shared/StaticCairoText.h"
#include "unity-shared/UBusWrapper.h"

#include <UnityCore/GLibSource.h>

#include "ResultView.h"

namespace nux
{
class AbstractPaintLayer;
class TextureLayer;
}


namespace unity::dash
{

class HSeparator;

class PlacesGroup : public nux::View, public debug::Introspectable
{

    public:
    using Ptr = std::shared_ptr<PlacesGroup>;

    PlacesGroup(dash::StyleInterface &style);

    nux::Property<double> scale;

    void SetIcon(std::string const &icon);
    void SetName(std::string const &name);
    void SetHeaderCountVisible(bool disable);

    StaticCairoText *GetLabel();
    StaticCairoText *GetExpandLabel();

    void SetChildView(dash::ResultView *view);
    dash::ResultView *GetChildView();

    void SetChildLayout(nux::Layout *layout);

    void Relayout();

    void SetCounts(unsigned n_total_items);

    [[nodiscard]] virtual bool IsExpandable() const;
    virtual void SetExpanded(bool is_expanded);
    [[nodiscard]] virtual bool GetExpanded() const;

    void PushExpanded();
    void PopExpanded();

    void SetResultsPreviewAnimationValue(float preview_animation);

    [[nodiscard]] int GetHeaderHeight() const;
    [[nodiscard]] bool HeaderIsFocusable() const;
    [[nodiscard]] nux::View *GetHeaderFocusableView() const;

    void SetFiltersExpanded(bool filters_expanded);

    nux::SimpleSignal<void(PlacesGroup *)> expanded;

    [[nodiscard]] glib::Variant GetCurrentFocus() const;
    void SetCurrentFocus(glib::Variant const &variant);

    protected:
    long ComputeContentSize() override;

    void Draw(nux::GraphicsEngine &graphics_engine, bool force_draw) override;
    void DrawContent(nux::GraphicsEngine &graphics_engine, bool force_draw) override;

    // Key navigation
    bool AcceptKeyNavFocus() override;

    // Introspection
    [[nodiscard]] virtual std::string GetName() const;
    virtual void AddProperties(debug::IntrospectionData &);

    private:
    void Refresh();

    [[nodiscard]] bool HeaderHasKeyFocus() const;
    [[nodiscard]] bool ShouldBeHighlighted() const;

    void DrawSeparatorChanged(bool draw);
    void RecvMouseClick(int x, int y, unsigned long button_flags, unsigned long key_flags);
    void RecvMouseEnter(int x, int y, unsigned long button_flags, unsigned long key_flags);
    void RecvMouseLeave(int x, int y, unsigned long button_flags, unsigned long key_flags);
    void OnLabelActivated(nux::Area *label);
    void OnLabelFocusChanged(nux::Area *label, bool has_focus, nux::KeyNavDirection direction);
    bool OnIdleRelayout();
    void RefreshLabel();

    void UpdatePlacesGroupSize();
    void UpdateResultViewPadding();
    void UpdateScale(double scale);
    void UpdateVisibleItems(int visible_items);

    private:
    std::string _category_id;
    dash::StyleInterface &_style;

    nux::VLayout *_group_layout;
    nux::View *_header_view;
    nux::HLayout *_header_layout;
    nux::HLayout *_text_layout;
    nux::HLayout *_expand_label_layout;
    nux::HLayout *_expand_layout;
    nux::VLayout *_child_layout;
    nux::SpaceLayout *_space_layout;
    dash::ResultView *_child_view;
    std::unique_ptr<nux::AbstractPaintLayer> _focus_layer;

    IconTexture *_icon;
    StaticCairoText *_name;
    StaticCairoText *_expand_label;
    IconTexture *_expand_icon;

    bool _using_filters_background;
    std::unique_ptr<nux::TextureLayer> _background_layer;

    bool _is_expanded;
    bool _is_expanded_pushed;
    unsigned _n_visible_items_in_unexpand_mode;
    unsigned _n_total_items;
    std::string _cached_name;
    nux::Geometry _cached_geometry;

    bool _coverflow_enabled;

    bool _disabled_header_count;

    std::unique_ptr<Source>_relayout_idle;
    UBusManager _ubus;

    friend class TestScopeView;
};

} // namespace unity::dash


#endif
