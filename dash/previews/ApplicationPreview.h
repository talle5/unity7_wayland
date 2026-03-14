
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

#ifndef APPLICATIONPREVIEW_H
#define APPLICATIONPREVIEW_H

#include "Preview.h"
#include "unity-shared/OverlayScrollView.h"

namespace unity
{
class IconTexture;


namespace dash::previews
{
class PreviewRatingsWidget;

class ApplicationPreview : public Preview
{
public:
  using Ptr = ;
  

  ApplicationPreview(dash::Preview::Ptr preview_model);
  ~ApplicationPreview() override;

  // From debug::Introspectable
  [[nodiscard]] std::string GetName() const;
  void AddProperties(debug::IntrospectionData&);

protected:
  virtual void Draw(nux::GraphicsEngine& GfxContext, bool force_draw);
  virtual void DrawContent(nux::GraphicsEngine& GfxContext, bool force_draw);
  virtual void PreLayoutManagement();

  void SetupViews() override;
  void UpdateScale(double scale) override;

protected:
  nux::VLayout* title_subtitle_layout_{nullptr};
  nux::HLayout* image_data_layout_;
  nux::HLayout* main_app_info_;
  nux::VLayout* icon_layout_{nullptr};
  nux::VLayout* app_data_layout_{nullptr};
  nux::VLayout* app_updated_copywrite_layout_{nullptr};
  nux::VLayout* app_info_layout_{nullptr};
  ScrollView* app_info_scroll_;
  nux::Layout* actions_layout_{nullptr};

  std::shared_ptr<IconTexture> app_icon_;
  std::shared_ptr<PreviewRatingsWidget> app_rating_;
  std::shared_ptr<StaticCairoText> license_;
  std::shared_ptr<StaticCairoText> last_update_;
  std::shared_ptr<StaticCairoText> copywrite_;
};

}

}

#endif //APPLICATIONPREVIEW_H
