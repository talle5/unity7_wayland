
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
 *
 * Authored by: Andrea Cimitan <andrea.cimitan@canonical.com>
 *              Nick Dedekind <nick.dedekind@canonical.com>
 *
 */

#ifndef COVERART_H
#define COVERART_H

#include "../Nux/View.h"
#include <UnityCore/ApplicationPreview.h>
#include <UnityCore/GLibSource.h>

#include "ThumbnailGenerator.h"
#include "unity-shared/Introspectable.h"
#include "unity-shared/StaticCairoText.h"



namespace unity::dash::previews
{

class CoverArt : public nux::View, public unity::debug::Introspectable
{
    public:
    using Ptr = std::shared_ptr<CoverArt>;

    CoverArt();
    ~CoverArt() override;

    // Use for setting an image which is already an image (path to iamge, gicon).
    void SetImage(std::string const &image_hint);
    // Use for generating an image for a uri which is not necessarily an image.
    void GenerateImage(std::string const &uri);

    void SetNoImageAvailable();

    void SetFont(std::string const &font);

    nux::Property<double> scale;

    protected:
    void Draw(nux::GraphicsEngine &gfx_engine, bool force_draw) override;
    void DrawContent(nux::GraphicsEngine &gfx_engine, bool force_draw) override;

    bool AcceptKeyNavFocus() override { return false; }

    void SetupViews();

    void OnThumbnailGenerated(std::string const &uri);
    void OnThumbnailError(std::string const &error_hint);
    bool OnFrameTimeout();

    void IconLoaded(std::string const &texid, int max_width, int max_height,
                    glib::Object<GdkPixbuf> const &pixbuf);
    void TextureLoaded(std::string const &texid, int max_width, int max_height,
                       glib::Object<GdkPixbuf> const &pixbuf);

    void StartWaiting();
    void StopWaiting();

    [[nodiscard]] virtual std::string GetName() const;
    virtual void AddProperties(debug::IntrospectionData &);

    private:
    void UpdateScale(double scale);

    std::shared_ptr<nux::IOpenGLBaseTexture> texture_screenshot_;
    StaticCairoText *overlay_text_;

    std::string image_hint_;
    unsigned int thumb_handle_{0};
    int slot_handle_{0};
    bool stretch_image_{false};
    ThumbnailNotifier::Ptr notifier_;

    // Spinner
    bool waiting_{false};
    std::shared_ptr<nux::IOpenGLBaseTexture> spin_;
    std::unique_ptr<Source>spinner_timeout_;
    std::unique_ptr<Source>frame_timeout_;
    nux::Matrix4 rotate_matrix_;
    float rotation_{0.0};

    using LayerPtr = ;
    LayerPtr bg_layer_;
};

}



#endif // APPLICATIONSCREENSHOT_H
