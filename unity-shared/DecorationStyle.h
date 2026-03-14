
/*
 * Copyright (C) 2013 Canonical Ltd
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
 * Authored by: Marco Trevisan <marco.trevisan@canonical.com>
 */

#ifndef UNITY_DECORATION_STYLE
#define UNITY_DECORATION_STYLE

#include "../NuxCore/ModernSignals.h"
#include "../NuxCore/Rect.h"
#include <cairo/cairo.h>

#include <memory>
#include <vector>

struct _GtkStyleContext;


namespace unity::decoration
{

enum class Side : unsigned {
    TOP = 0,
    LEFT,
    RIGHT,
    BOTTOM,
};

enum class Alignment { LEFT, CENTER, RIGHT, FLOATING };

enum class WidgetState : unsigned {
    NORMAL,
    PRELIGHT,
    PRESSED,
    DISABLED,
    BACKDROP,
    BACKDROP_PRELIGHT,
    BACKDROP_PRESSED,
    Size
};

enum class WindowButtonType : unsigned { CLOSE, MINIMIZE, UNMAXIMIZE, MAXIMIZE, Size };

enum class WMEvent { DOUBLE_CLICK = 1, MIDDLE_CLICK = 2, RIGHT_CLICK = 3 };

enum class WMAction {
    TOGGLE_SHADE,
    TOGGLE_MAXIMIZE,
    TOGGLE_MAXIMIZE_HORIZONTALLY,
    TOGGLE_MAXIMIZE_VERTICALLY,
    MINIMIZE,
    SHADE,
    MENU,
    LOWER,
    NONE
};

struct Border {
    Border(int top, int left, int right, int bottom)
        : top(top), left(left), right(right), bottom(bottom)
    {
    }

    Border() : Border(0, 0, 0, 0) {}

    int top;
    int left;
    int right;
    int bottom;
};

class Style
{
    public:
    using Ptr = std::shared_ptr<Style>;

    static Style::Ptr const &Get();
    ~Style();

    nux::Property<std::string> theme;
    nux::Property<std::string> font;
    nux::Property<std::string> title_font;
    nux::Property<unsigned> grab_wait;
    nux::Property<double> font_scale;

    [[nodiscard]] decoration::Border const &Border() const;
    [[nodiscard]] decoration::Border const &InputBorder() const;
    [[nodiscard]] decoration::Border const &CornerRadius() const;
    [[nodiscard]] decoration::Border Padding(Side, WidgetState ws = WidgetState::NORMAL) const;

    [[nodiscard]] nux::Point2D<float> ShadowOffset() const;
    [[nodiscard]] nux::RGBA ActiveShadowColor() const;
    [[nodiscard]] unsigned ActiveShadowRadius() const;
    [[nodiscard]] nux::RGBA InactiveShadowColor() const;
    [[nodiscard]] unsigned InactiveShadowRadius() const;

    [[nodiscard]] unsigned GlowSize() const;
    [[nodiscard]] nux::RGBA const &GlowColor() const;

    [[nodiscard]] Alignment TitleAlignment() const;
    [[nodiscard]] float TitleAlignmentValue() const;
    [[nodiscard]] int TitleIndent() const;
    Side TitleNaturalSize(std::string const &);
    Side MenuItemNaturalSize(std::string const &);

    [[nodiscard]] std::string ThemedFilePath(std::string const &basename,
                               std::vector<std::string> const &extra_folders = {}) const;

    [[nodiscard]] std::string WindowButtonFile(WindowButtonType, WidgetState) const;
    void DrawWindowButton(WindowButtonType, WidgetState, cairo_t *, double width, double height);

    [[nodiscard]] WMAction WindowManagerAction(WMEvent) const;
    [[nodiscard]] int DoubleClickMaxDistance() const;
    [[nodiscard]] int DoubleClickMaxTimeDelta() const;

    void DrawSide(Side, WidgetState, cairo_t *, double width, double height);
    void DrawTitle(std::string const &, WidgetState, cairo_t *, double width, double height,
                   nux::Rect const &bg_geo = nux::Rect(), _GtkStyleContext *ctx = nullptr);
    void DrawMenuItem(WidgetState, cairo_t *, double width, double height);
    void DrawMenuItemEntry(std::string const &, WidgetState, cairo_t *, double width,
                           double height, nux::Rect const &bg_geo = nux::Rect());
    void DrawMenuItemIcon(std::string const &, WidgetState, cairo_t *, int size);

    private:
    Style();
    Style(Style const &)            = delete;
    Style &operator=(Style const &) = delete;

    struct Impl;
    std::unique_ptr<Impl> impl_;
};

} // decoration namespace
// unity namespace

#endif
