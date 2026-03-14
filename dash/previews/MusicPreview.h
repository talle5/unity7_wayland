
/*
 * Copyright 2012 Canonical Ltd.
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
 * Authored by: Nick Dedekind <nick.dedekind@canonical.com>
 *
 */

#ifndef MUSICPREVIEW_H
#define MUSICPREVIEW_H

#include "Preview.h"
#include "unity-shared/OverlayScrollView.h"
#include "unity-shared/IconTexture.h"



namespace unity::dash::previews
{
class Tracks;

class MusicPreview : public Preview
{
public:
  using Ptr = ;
  

  MusicPreview(dash::Preview::Ptr preview_model);
  ~MusicPreview() override;

  // From debug::Introspectable
  [[nodiscard]] std::string GetName() const;
  void AddProperties(debug::IntrospectionData&);

protected:
  virtual void Draw(nux::GraphicsEngine& GfxContext, bool force_draw);
  virtual void DrawContent(nux::GraphicsEngine& GfxContext, bool force_draw);
  virtual void PreLayoutManagement();

  void SetupViews() override;
  void UpdateScale(double scale) override;

  void OnNavigateOut() override;

  bool HasUbuntuOneCredentials();

protected:
  std::shared_ptr<Tracks> tracks_;
  std::shared_ptr<StaticCairoText> warning_msg_;
  std::shared_ptr<IconTexture> warning_texture_;
  std::string no_credentials_message_;

  nux::Layout* actions_layout_;
  nux::HLayout* image_data_layout_;
  nux::VLayout* icon_layout_;
  nux::VLayout* album_data_layout_;
 };

}



#endif // MUSICPREVIEW_H
