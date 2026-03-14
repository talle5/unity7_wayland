
/*
 * Copyright (C) 2012 Canonical Ltd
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
 * Authored by: Manuel de la Pena <manuel.delapena@canonical.com>
 */

#ifndef TEXTINPUT_H
#define TEXTINPUT_H

#include <UnityCore/GLibSignal.h>
#include <UnityCore/GLibSource.h>

#include "IMTextEntry.h"
#include "Introspectable.h"
#include "RawPixel.h"
#include "SearchBarSpinner.h"

namespace nux
{
class AbstractPaintLayer;
class LayeredLayout;
class LinearLayout;
class HLayout;
}

namespace unity
{
class IconTexture;
class StaticCairoText;
class SearchBarSpinner;

class TextInput : public unity::debug::Introspectable, public nux::View
{

    public:
    using Ptr = std::shared_ptr<TextInput>;
    TextInput(NUX_FILE_LINE_PROTO);

    void SetSpinnerVisible(bool visible);
    void SetSpinnerState(SpinnerState spinner_state);

    void EnableCapsLockWarning() const;

    [[nodiscard]] IMTextEntry *text_entry() const;

    nux::Property<std::string> activator_icon;
    nux::Property<RawPixel> activator_icon_size;
    nux::Property<nux::RGBA> background_color;
    nux::Property<nux::RGBA> border_color;
    nux::Property<int> border_radius;
    nux::Property<std::string> input_string;
    nux::Property<std::string> input_hint;
    nux::Property<std::string> hint_font_name;
    nux::Property<int> hint_font_size;
    nux::Property<nux::RGBA> hint_color;
    nux::Property<bool> im_active;
    nux::Property<bool> im_preedit;
    nux::Property<bool> show_activator;
    nux::Property<bool> show_lock_warnings;
    nux::Property<double> scale;

    private:
    void UpdateFont();
    void UpdateHintFont();
    void UpdateHintColor();
    void Draw(nux::GraphicsEngine &GfxContext, bool force_draw) override;
    void DrawContent(nux::GraphicsEngine &GfxContext, bool force_draw) override;
    void UpdateBackground(bool force);
    void UpdateScale(double);
    void UpdateSize();
    void UpdateTextures();

    [[nodiscard]] std::string GetName() const override;
    void AddProperties(debug::IntrospectionData &) override;

    bool AcceptKeyNavFocus() override;
    bool ShouldBeHighlighted();
    void CheckLocks();
    void OnLockStateChanged(bool);

    std::shared_ptr<nux::IOpenGLBaseTexture> LoadActivatorIcon(std::string const &icon_file,
                                                               int icon_size);
    std::shared_ptr<nux::IOpenGLBaseTexture> LoadWarningIcon(int icon_size);
    void LoadWarningTooltip();

    void PaintWarningTooltip(nux::GraphicsEngine &graphics_engine);

    protected:
    void OnInputHintChanged();
    void OnMouseButtonDown(int x, int y, unsigned long button_flags, unsigned long key_flags);
    void OnEndKeyFocus();

    // getters & setters

    [[nodiscard]] std::string get_input_string() const;
    bool set_input_string(std::string const &string);
    [[nodiscard]] bool get_im_active() const;
    [[nodiscard]] bool get_im_preedit() const;

    // instance vars
    StaticCairoText *hint_;
    IMTextEntry *pango_entry_;

    private:
    std::unique_ptr<nux::AbstractPaintLayer> bg_layer_;
    std::unique_ptr<nux::AbstractPaintLayer> highlight_layer_;
    nux::HLayout *layout_;
    nux::HLayout *hint_layout_;
    nux::LayeredLayout *layered_layout_;
    SearchBarSpinner *spinner_;

    nux::Property<bool> caps_lock_on;
    int last_width_;
    int last_height_;

    IconTexture *warning_;
    IconTexture *activator_;
    std::shared_ptr<nux::IOpenGLBaseTexture> warning_tooltip_;

    std::unique_ptr<Source>tooltip_timeout_;
    glib::SignalManager sig_manager_;
};

}

#endif
