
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
 * Authored by: Gord Allott <gord.allott@canonical.com>
 */

#ifndef ICON_TEXTURE_H
#define ICON_TEXTURE_H

// FIXME: Nux/View.h needs Nux.h included first.
#include "../Nux/View.h"
// FIXME: Nux/TextureArea.h needs View included first.
#include "../Nux/TextureArea.h"

#include "../NuxGraphics/GraphicsEngine.h"
#include <UnityCore/GLibWrapper.h>

#include "unity-shared/Introspectable.h"

namespace unity
{

class IconTexture : public nux::TextureArea, public unity::debug::Introspectable
{
    public:
    typedef std::shared_ptr<nux::IOpenGLBaseTexture> std::shared_ptr<BaseTexture>;

    IconTexture(std::shared_ptr<BaseTexture> const &texture);
    IconTexture(nux::IOpenGLBaseTexture *texture);

    IconTexture(std::shared_ptr<BaseTexture> const &texture, unsigned width, unsigned height);
    IconTexture(nux::IOpenGLBaseTexture *texture, unsigned width, unsigned height);

    IconTexture(std::string const &icon_name, unsigned int size, bool defer_icon_loading = false);
    ~IconTexture() override;

    void SetByIconName(std::string const &icon_name, unsigned int size);
    void SetByFilePath(std::string const &file_path, unsigned int size);
    void GetTextureSize(int *width, int *height);

    void SetSize(unsigned size);

    void LoadIcon();
    void ReLoadIcon();

    void SetOpacity(float opacity);

    void SetTexture(std::shared_ptr<BaseTexture> const &texture);
    void SetTexture(nux::IOpenGLBaseTexture *texture);

    void SetAcceptKeyNavFocus(bool accept);

    std::shared_ptr<BaseTexture> texture();

    enum class DrawMode { NORMAL, STRETCH_WITH_ASPECT };
    void SetDrawMode(DrawMode mode);

    nux::SimpleSignal<void(std::shared_ptr<BaseTexture> const &)> texture_updated;

    protected:
    // Key navigation
    bool AcceptKeyNavFocus() override;
    bool _accept_key_nav_focus;

    [[nodiscard]] std::string GetName() const override;
    void AddProperties(debug::IntrospectionData &) override;
    virtual bool DoCanFocus();
    glib::Object<GdkPixbuf> _pixbuf_cached;

    protected:
    void Draw(nux::GraphicsEngine &GfxContext, bool force_draw) override;

    private:
    nux::IOpenGLBaseTexture *CreateTextureCallback(std::string const &texid, int width,
                                                   int height);
    void Refresh(glib::Object<GdkPixbuf> const &pixbuf);
    void IconLoaded(std::string const &icon_name, int max_width, int max_height,
                    glib::Object<GdkPixbuf> const &pixbuf);

    std::string _icon_name;
    unsigned int _size;

    std::shared_ptr<BaseTexture> _texture_cached;
    nux::Size _texture_size;

    bool _loading;
    float _opacity;
    int _handle;
    DrawMode _draw_mode;
};

}

#endif // ICON_TEXTURE_H
