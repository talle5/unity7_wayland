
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
 * Authored by: Mirco Müller <mirco.mueller@canonical.com
 */

#ifndef DASH_STYLE_H
#define DASH_STYLE_H

#include "DashStyleInterface.h"

#include "../Nux/AbstractButton.h"
#include "../Nux/View.h"

#include <cairo.h>

namespace nux
{
class AbstractPaintLayer;
}


namespace unity::dash
{
typedef std::shared_ptr<nux::IOpenGLBaseTexture> std::shared_ptr<BaseTexture>;

enum class StockIcon { CHECKMARK, CROSS, GRID_VIEW, FLOW_VIEW, STAR };

enum class Alignment { LEFT, CENTER, RIGHT };

enum class Orientation { UP, DOWN, LEFT, RIGHT };

enum class BlendMode { NORMAL, MULTIPLY, SCREEN };

enum class FontWeight { LIGHT, REGULAR, BOLD };

enum class Segment { LEFT, MIDDLE, RIGHT };

enum class Arrow { LEFT, RIGHT, BOTH, NONE };

class Style : public StyleInterface
{
    public:
    Style();
    ~Style() override;

    static Style &Instance();

    virtual bool LockScreenButton(cairo_t *cr, std::string const &label, int font_px_size);

    virtual bool Button(cairo_t *cr, nux::ButtonVisualState state, std::string const &label,
                        int font_px_size = -1, Alignment alignment = Alignment::CENTER,
                        bool zeromargin = false);

    virtual bool SquareButton(cairo_t *cr, nux::ButtonVisualState state, std::string const &label,
                              bool curve_bottom, int font_px_size = -1,
                              Alignment alignment = Alignment::CENTER, bool zeromargin = false);

    nux::AbstractPaintLayer *FocusOverlay(int width, int height) override;

    virtual bool ButtonFocusOverlay(cairo_t *cr, float alpha = 0.50f);

    virtual bool MultiRangeSegment(cairo_t *cr, nux::ButtonVisualState state,
                                   std::string const &label, int font_px_size, Arrow arrow,
                                   Segment segment);

    virtual bool MultiRangeFocusOverlay(cairo_t *cr, Arrow arrow, Segment segment);

    virtual bool TrackViewNumber(cairo_t *cr, nux::ButtonVisualState state,
                                 std::string const &trackNumber);

    virtual bool TrackViewPlay(cairo_t *cr, nux::ButtonVisualState state);

    virtual bool TrackViewPause(cairo_t *cr, nux::ButtonVisualState state);

    virtual bool TrackViewProgress(cairo_t *cr);

    virtual bool SeparatorVert(cairo_t *cr);

    virtual bool SeparatorHoriz(cairo_t *cr);

    [[nodiscard]] RawPixel GetButtonGarnishSize() const;

    [[nodiscard]] RawPixel GetSeparatorGarnishSize() const;

    void Blur(cairo_t *cr, int size);

    void RoundedRect(cairo_t *cr, double aspect, double x, double y, double cornerRadius,
                     double width, double height);

    [[nodiscard]] nux::RGBA const &GetTextColor() const;

    [[nodiscard]] RawPixel GetTileGIconSize() const;
    [[nodiscard]] RawPixel GetTileImageSize() const;
    [[nodiscard]] RawPixel GetTileWidth() const;
    [[nodiscard]] RawPixel GetTileHeight() const;
    [[nodiscard]] RawPixel GetTileIconHightlightHeight() const;
    [[nodiscard]] RawPixel GetTileIconHightlightWidth() const;

    [[nodiscard]] RawPixel GetHomeTileIconSize() const;
    [[nodiscard]] RawPixel GetHomeTileWidth() const;
    [[nodiscard]] RawPixel GetHomeTileHeight() const;

    [[nodiscard]] RawPixel GetTextLineHeight() const;

    [[nodiscard]] std::shared_ptr<BaseTexture> const &GetCategoryBackground() const;
    [[nodiscard]] std::shared_ptr<BaseTexture> const &GetCategoryBackgroundNoFilters() const;

    [[nodiscard]] std::shared_ptr<BaseTexture> GetDashHorizontalTile(double scale) const;
    [[nodiscard]] std::shared_ptr<BaseTexture> GetDashHorizontalTileMask(double scale) const;
    [[nodiscard]] std::shared_ptr<BaseTexture> GetDashRightTile(double scale) const;
    [[nodiscard]] std::shared_ptr<BaseTexture> GetDashRightTileMask(double scale) const;
    [[nodiscard]] std::shared_ptr<BaseTexture> GetDashTopLeftTile(double scale) const;
    [[nodiscard]] std::shared_ptr<BaseTexture> GetDashLeftTile(double scale) const;
    [[nodiscard]] std::shared_ptr<BaseTexture> GetDashTopTile(double scale) const;

    [[nodiscard]] std::shared_ptr<BaseTexture> GetDashCorner(double scale) const;
    [[nodiscard]] std::shared_ptr<BaseTexture> GetDashCornerMask(double scale) const;
    [[nodiscard]] std::shared_ptr<BaseTexture> GetDashLeftCorner(double scale) const;
    [[nodiscard]] std::shared_ptr<BaseTexture> GetDashLeftCornerMask(double scale) const;
    [[nodiscard]] std::shared_ptr<BaseTexture> GetDashRightCorner(double scale) const;
    [[nodiscard]] std::shared_ptr<BaseTexture> GetDashRightCornerMask(double scale) const;

    [[nodiscard]] RawPixel GetDashHorizontalBorderHeight() const;
    [[nodiscard]] RawPixel GetDashVerticalBorderWidth() const;

    [[nodiscard]] std::shared_ptr<BaseTexture> const &GetDashShine() const;

    [[nodiscard]] std::shared_ptr<BaseTexture> GetSearchMagnifyIcon(double scale) const;
    [[nodiscard]] std::shared_ptr<BaseTexture> GetSearchCircleIcon(double scale) const;
    [[nodiscard]] std::shared_ptr<BaseTexture> GetSearchCloseIcon(double scale) const;
    [[nodiscard]] std::shared_ptr<BaseTexture> GetSearchSpinIcon(double scale) const;

    [[nodiscard]] std::shared_ptr<BaseTexture> GetLockScreenActivator(double scale) const;

    [[nodiscard]] std::shared_ptr<BaseTexture> const &GetGroupUnexpandIcon() const;
    [[nodiscard]] std::shared_ptr<BaseTexture> const &GetGroupExpandIcon() const;

    [[nodiscard]] std::shared_ptr<BaseTexture> const &GetStarDeselectedIcon() const;
    [[nodiscard]] std::shared_ptr<BaseTexture> const &GetStarSelectedIcon() const;
    [[nodiscard]] std::shared_ptr<BaseTexture> const &GetStarHighlightIcon() const;

    [[nodiscard]] std::shared_ptr<BaseTexture> const &GetInformationTexture() const;

    [[nodiscard]] std::shared_ptr<BaseTexture> const &GetRefineTextureCorner() const;
    [[nodiscard]] std::shared_ptr<BaseTexture> const &GetRefineTextureDash() const;

    // Returns the width of the separator between the dash and the launcher.
    [[nodiscard]] RawPixel GetVSeparatorSize() const;

    // Returns the height of the separator between the dash and the top panel.
    [[nodiscard]] RawPixel GetHSeparatorSize() const;

    // Practically it is the space between the top border of the dash and the searchbar.
    [[nodiscard]] RawPixel GetDashViewTopPadding() const;

    // Search bar
    [[nodiscard]] RawPixel GetSearchBarLeftPadding() const;
    [[nodiscard]] RawPixel GetSearchBarRightPadding() const;
    [[nodiscard]] RawPixel GetSearchBarHeight() const;

    // Filter bar
    [[nodiscard]] RawPixel GetFilterResultsHighlightRightPadding() const;
    [[nodiscard]] RawPixel GetFilterResultsHighlightLeftPadding() const;
    [[nodiscard]] RawPixel GetFilterBarTopPadding() const;
    [[nodiscard]] RawPixel GetFilterHighlightPadding() const;
    [[nodiscard]] RawPixel GetSpaceBetweenFilterWidgets() const;
    [[nodiscard]] RawPixel GetAllButtonHeight() const;
    [[nodiscard]] RawPixel GetFilterBarLeftPadding() const;
    [[nodiscard]] RawPixel GetFilterBarRightPadding() const;
    [[nodiscard]] RawPixel GetFilterBarWidth() const;
    [[nodiscard]] RawPixel GetFilterButtonHeight() const;
    [[nodiscard]] RawPixel GetFilterViewRightPadding() const;

    [[nodiscard]] RawPixel GetSpaceBetweenScopeAndFilters() const;

    // Scrollbars
    [[nodiscard]] RawPixel GetOverlayScrollbarSize() const;
    [[nodiscard]] RawPixel GetScrollbarSize() const;
    [[nodiscard]] RawPixel GetScrollbarButtonsSize() const;

    [[nodiscard]] RawPixel GetOverlayScrollbarCornerRadius() const;
    [[nodiscard]] RawPixel GetScrollbarCornerRadius() const;

    [[nodiscard]] nux::RGBA GetOverlayScrollbarColor() const;
    [[nodiscard]] nux::RGBA GetScrollbarColor() const;
    [[nodiscard]] nux::RGBA GetScrollbarTrackColor() const;

    // Places Group
    [[nodiscard]] RawPixel GetCategoryIconSize() const override;
    [[nodiscard]] RawPixel GetCategoryHighlightHeight() const;
    [[nodiscard]] RawPixel GetPlacesGroupTopSpace() const override;
    [[nodiscard]] RawPixel GetPlacesGroupResultTopPadding() const override;
    [[nodiscard]] RawPixel GetPlacesGroupResultLeftPadding() const override;
    [[nodiscard]] RawPixel GetCategoryHeaderLeftPadding() const override;
    [[nodiscard]] RawPixel GetCategorySeparatorLeftPadding() const;
    [[nodiscard]] RawPixel GetCategorySeparatorRightPadding() const;

    nux::SimpleSignal<void()> changed;
    nux::SimpleSignal<void()> textures_changed;

    nux::Property<int> columns_number;
    nux::Property<bool> always_maximised;
    nux::Property<bool> preview_mode;

    private:
    class Impl;
    Impl *pimpl;
};

}


#endif // DASH_STYLE_H
