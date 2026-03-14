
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
 * Authored by: Jay Taoko <jay.taoko@canonical.com>
 * Authored by: Mirco Müller <mirco.mueller@canonical.com>
 */

#ifndef UNITYSHARED_STATICCAIROTEXT_H
#define UNITYSHARED_STATICCAIROTEXT_H

#include <pango/pango.h>
#include <string>

#include "../Nux/View.h"

#include "unity-shared/Introspectable.h"

namespace unity
{
class Validator;

class StaticCairoText : public nux::View, public unity::debug::Introspectable
{

    public:
    enum EllipsizeState {
        NUX_ELLIPSIZE_END,
        NUX_ELLIPSIZE_START,
        NUX_ELLIPSIZE_MIDDLE,
        NUX_ELLIPSIZE_NONE,
    };

    enum AlignState {
        NUX_ALIGN_LEFT,
        NUX_ALIGN_CENTRE,
        NUX_ALIGN_RIGHT,
        NUX_ALIGN_TOP    = NUX_ALIGN_LEFT,
        NUX_ALIGN_BOTTOM = NUX_ALIGN_RIGHT
    };

    enum UnderlineState {
        NUX_UNDERLINE_NONE,
        NUX_UNDERLINE_SINGLE,
        NUX_UNDERLINE_DOUBLE,
        NUX_UNDERLINE_LOW
    };

    StaticCairoText(std::string const &text);
    StaticCairoText(std::string const &text, bool escape_text);
    ~StaticCairoText() override;

    void PreLayoutManagement() override;

    long PostLayoutManagement(long layoutResult) override;

    void Draw(nux::GraphicsEngine &gfxContext, bool forceDraw) override;

    void DrawContent(nux::GraphicsEngine &gfxContext, bool forceDraw) override;

    // public API
    void SetText(std::string const &text, bool escape_text = false);
    void SetTextAlpha(unsigned int alpha);
    void SetTextColor(nux::RGBA const &textColor) override;
    void SetTextEllipsize(EllipsizeState state);
    void SetTextAlignment(AlignState state);
    void SetTextVerticalAlignment(AlignState state);

    void SetFont(std::string const &font);
    void SetFontSize(int);
    void SetFontWeight(PangoWeight);
    std::string GetFont();

    void SetUnderline(UnderlineState underline);
    void SetLines(int maximum_lines);
    void SetLineSpacing(float line_spacing);

    [[nodiscard]] std::string GetText() const;
    [[nodiscard]] nux::RGBA GetTextColor() const override;

    [[nodiscard]] int GetLineCount() const;
    [[nodiscard]] int GetBaseline() const;

    void GetTextExtents(int &width, int &height) const;
    [[nodiscard]] nux::Size GetTextExtents() const;

    void SetScale(double);
    [[nodiscard]] double GetScale() const;

    nux::SimpleSignal<void(StaticCairoText *)> sigTextChanged;
    nux::SimpleSignal<void(StaticCairoText *)> sigTextColorChanged;
    nux::SimpleSignal<void(StaticCairoText *)> sigFontChanged;

    void SetAcceptKeyNavFocus(bool accept);

    void SetMaximumSize(int w, int h) override;
    void SetMaximumWidth(int w) override;

    static std::string GetEscapedText(std::string const &text);

    protected:
    // Key navigation
    bool AcceptKeyNavFocus() override;

    std::vector<unsigned> GetTextureStartIndices();
    std::vector<unsigned> GetTextureEndIndices();

    // From debug::Introspectable
    [[nodiscard]] std::string GetName() const override;
    void AddProperties(debug::IntrospectionData &) override;

    private:
    struct Impl;
    Impl *pimpl;
};
}

#endif // STATICCAIROTEXT_H
