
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
 * Authored by: Nick Dedekind <nick.dedekind@canonical.com>
 *
 */

#ifndef PREVIEWSTYLE_H
#define PREVIEWSTYLE_H


#include "../Nux/View.h"

#include <string>
#include <memory>

#include "unity-shared/RawPixel.h"

namespace nux
{
  class BaseTexture;
  class AbstractPaintLayer;
}



namespace unity::dash::previews
{

enum class Orientation {
  UP,
  DOWN,
  LEFT,
  RIGHT
};

class Style
{
public:
  Style();
  ~Style();

  static Style& Instance();

  [[nodiscard]] RawPixel GetNavigatorWidth() const;
  [[nodiscard]] RawPixel GetNavigatorIconSize() const;

  [[nodiscard]] RawPixel GetPreviewWidth() const;
  [[nodiscard]] RawPixel GetPreviewHeight() const;
  [[nodiscard]] RawPixel GetPreviewTopPadding() const;

  [[nodiscard]] RawPixel GetDetailsTopMargin() const;
  [[nodiscard]] RawPixel GetDetailsBottomMargin() const;
  [[nodiscard]] RawPixel GetDetailsRightMargin() const;
  [[nodiscard]] RawPixel GetDetailsLeftMargin() const;
  [[nodiscard]] RawPixel GetPanelSplitWidth() const;

  [[nodiscard]] RawPixel GetSpaceBetweenTitleAndSubtitle() const;

  [[nodiscard]] RawPixel GetActionButtonHeight() const;
  [[nodiscard]] RawPixel GetSpaceBetweenActions() const;
  [[nodiscard]] RawPixel GetActionButtonMaximumWidth() const;

  [[nodiscard]] RawPixel GetDetailsPanelMinimumWidth() const;

  [[nodiscard]] RawPixel GetInfoHintIconSizeWidth() const;
  [[nodiscard]] RawPixel GetInfoHintNameMinimumWidth() const;
  [[nodiscard]] RawPixel GetInfoHintNameMaximumWidth() const;

  [[nodiscard]] RawPixel GetCommentNameMinimumWidth() const;
  [[nodiscard]] RawPixel GetCommentNameMaximumWidth() const;

  [[nodiscard]] float GetDescriptionLineSpacing() const;
  [[nodiscard]] RawPixel GetDescriptionLineCount() const;

  [[nodiscard]] RawPixel GetRatingWidgetHeight() const;

  [[nodiscard]] bool GetShadowBackgroundEnabled() const;

  [[nodiscard]] std::string title_font() const;
  [[nodiscard]] std::string subtitle_size_font() const;
  [[nodiscard]] std::string description_font() const;

  [[nodiscard]] std::string action_font() const;
  [[nodiscard]] std::string action_extra_font() const;

  [[nodiscard]] nux::AbstractPaintLayer* GetBackgroundLayer() const;

  ////////////////////////////////
  // Application Preview
  [[nodiscard]] std::string app_license_font() const;
  [[nodiscard]] std::string app_last_update_font() const;
  [[nodiscard]] std::string app_copywrite_font() const;
  [[nodiscard]] std::string info_hint_font() const;
  [[nodiscard]] std::string info_hint_bold_font() const;
  [[nodiscard]] std::string user_rating_font() const;
  [[nodiscard]] std::string no_preview_image_font() const;

  [[nodiscard]] float GetAppImageAspectRatio() const;

  [[nodiscard]] RawPixel GetAppIconAreaWidth() const;
  [[nodiscard]] RawPixel GetSpaceBetweenIconAndDetails() const;
   ////////////////////////////////

  ////////////////////////////////
  // Music Preview
  [[nodiscard]] std::string track_font() const;
  [[nodiscard]] std::string u1_warning_font() const;
  nux::IOpenGLBaseTexture* GetWarningIcon();

  [[nodiscard]] RawPixel GetTrackHeight() const;
  ////////////////////////////////

  ////////////////////////////////
  // Movie Preview
  [[nodiscard]] float GetVideoImageAspectRatio() const;

  [[nodiscard]] RawPixel GetTrackBarHeight() const;
  [[nodiscard]] RawPixel GetMusicDurationWidth() const;
  [[nodiscard]] RawPixel GetStatusIconSize() const;
  ////////////////////////////////

  ////////////////////////////////
  // Social Preview
  [[nodiscard]] RawPixel GetAvatarAreaWidth() const;
  [[nodiscard]] RawPixel GetAvatarAreaHeight() const;

  [[nodiscard]] std::string content_font() const;

  ////////////////////////////////

  nux::IOpenGLBaseTexture* GetNavLeftIcon();
  nux::IOpenGLBaseTexture* GetNavRightIcon();
  nux::IOpenGLBaseTexture* GetPlayIcon();
  nux::IOpenGLBaseTexture* GetPauseIcon();
  nux::IOpenGLBaseTexture* GetLockIcon();

  ////////////////////////////////
  // Payment Preview
  [[nodiscard]] std::string payment_title_font() const;
  [[nodiscard]] std::string payment_subtitle_font() const;
  [[nodiscard]] std::string payment_prize_title_font() const;
  [[nodiscard]] std::string payment_prize_subtitle_font() const;
  [[nodiscard]] std::string payment_intro_font() const;
  [[nodiscard]] std::string payment_form_labels_font() const;
  [[nodiscard]] std::string payment_form_data_font() const;
  [[nodiscard]] std::string payment_form_actions_font() const;
  [[nodiscard]] std::string payment_text_input_font() const;
  [[nodiscard]] nux::RGBA payment_error_color() const;


  [[nodiscard]] RawPixel GetPaymentIconAreaWidth() const;
  [[nodiscard]] RawPixel GetPaymentTextInputHeight() const;
  [[nodiscard]] RawPixel GetPaymentLockWidth() const;
  [[nodiscard]] RawPixel GetPaymentLockHeight() const;
  [[nodiscard]] RawPixel GetPaymentHeaderWidth() const;
  [[nodiscard]] RawPixel GetPaymentHeaderSpace() const;
  [[nodiscard]] RawPixel GetPaymentFormSpace() const;

  /////////////////////////////////

protected:
  class Impl;
  std::unique_ptr<Impl> pimpl;

};

}



#endif //PREVIEWSTYLE_H
