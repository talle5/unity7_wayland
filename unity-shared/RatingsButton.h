/*
 * Copyright 2011 Canonical Ltd.
 *
 * This program is free software: you can redistribute it and/or modify it
 * under the terms of the GNU Lesser General Public License version 3, as
 * published by the  Free Software Foundation.
 *
 * This program is distributed in the hope that it will be useful, but
 * WITHOUT ANY WARRANTY; without even the implied warranties of
 * MERCHANTABILITY, SATISFACTORY QUALITY or FITNESS FOR A PARTICULAR
 * PURPOSE.  See the applicable version of the GNU Lesser General Public
 * License for more details.
 *
 * You should have received a copy of both the GNU Lesser General Public
 * License version 3 along with this program.  If not, see
 * <http://www.gnu.org/licenses/>
 **
 * Authored by: Gordon Allott <gord.allott@canonical.com>
 *
 */

#ifndef UNITYSHELL_RATINGSBUTTONWIDGET_H
#define UNITYSHELL_RATINGSBUTTONWIDGET_H

#include <memory>

#include "../Nux/ToggleButton.h"
#include "unity-shared/Introspectable.h"
#include "unity-shared/RawPixel.h"

namespace unity
{

class RatingsButton : public unity::debug::Introspectable, public nux::ToggleButton
{
    public:
    RatingsButton(int star_size, int star_gap);

    nux::Property<double> scale;

    void SetEditable(bool editable);
    virtual void SetRating(float rating);
    [[nodiscard]] virtual float GetRating() const;

    protected:
    void Draw(nux::GraphicsEngine &GfxContext, bool force_draw) override;

    // Key-nav
    bool AcceptKeyNavFocus() override;
    bool InspectKeyEvent(unsigned int eventType, unsigned int keysym,
                                 const char *character) override;

    // Introspectable methods
    [[nodiscard]] std::string GetName() const;
    void AddProperties(debug::IntrospectionData &);

    private:
    void OnKeyDown(unsigned long event_type, unsigned long event_keysym, unsigned long event_state,
                   const char *character, unsigned short key_repeat_count);

    void RecvMouseUp(int x, int y, unsigned long button_flags, unsigned long key_flags);
    void RecvMouseDrag(int x, int y, int dx, int dy, unsigned long button_flags,
                       unsigned long key_flags);
    void RecvMouseMove(int x, int y, int dx, int dy, unsigned long button_flags,
                       unsigned long key_flags);
    void UpdateRatingToMouse(int x);

    protected:
    RawPixel star_size_;
    RawPixel star_gap_;
    bool editable_{true};
    float rating_{0.0};
    int focused_star_{-1};
};

} // namespace unity

#endif // UNITYSHELL_RATINGSBUTTONWIDGET_H
