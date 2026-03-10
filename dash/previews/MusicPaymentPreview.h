
/*
 * Copyright 2012-2013 Canonical Ltd.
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
 * Authored by: Manuel de la Pena <manuel.delapena@canonical.com>
 *
 */

#ifndef MUSIC_PAYMENT_PREVIEW_H
#define MUSIC_PAYMENT_PREVIEW_H


#include "../Nux/AbstractButton.h"
#include <UnityCore/PaymentPreview.h>
#include "ActionButton.h"
#include "ActionLink.h"
#include "PaymentPreview.h"
#include "unity-shared/IconTexture.h"
#include "unity-shared/TextInput.h"

namespace nux
{
class AbstractPaintLayer;
class StaticCairoText;
class VLayout;
}

namespace unity
{
namespace dash
{
namespace previews
{
class CoverArt;
class PreviewInfoHintWidget;

class MusicPaymentPreview : public PaymentPreview
{
public:
  typedef std::shared_ptr<MusicPaymentPreview> Ptr;
  

  MusicPaymentPreview(dash::Preview::Ptr preview_model);

private:
  void LoadActions();

protected:
  // key used to find the correct info hint
  static const std::string DATA_INFOHINT_ID;

  // keys of the data preview
  static const std::string DATA_PASSWORD_KEY;

  // ations ids
  static const std::string CHANGE_PAYMENT_ACTION;
  static const std::string FORGOT_PASSWORD_ACTION;
  static const std::string CANCEL_PURCHASE_ACTION;
  static const std::string PURCHASE_ALBUM_ACTION;

  // From debug::Introspectable
  std::string GetName() const;
  void AddProperties(debug::IntrospectionData&);

  nux::Layout* GetTitle();
  nux::Layout* GetPrice();
  nux::Layout* GetBody();
  nux::Layout* GetFormLabels();
  nux::Layout* GetFormFields();
  nux::Layout* GetFormActions();
  nux::Layout* GetFooter();

  const std::string GetErrorMessage(GVariant *dict);

  void OnActionActivated(ActionButton* button, std::string const& id);
  void OnActionLinkActivated(ActionLink* link, std::string const& id);

  virtual void SetupViews();
  virtual void UpdateScale(double scale) override;

  void PreLayoutManagement();

protected:
  // content elements
  std::shared_ptr<CoverArt> image_;
  std::shared_ptr<StaticCairoText> intro_;
  std::shared_ptr<StaticCairoText> title_;
  std::shared_ptr<StaticCairoText> subtitle_;
  std::shared_ptr<StaticCairoText> email_label_;
  std::shared_ptr<StaticCairoText> email_;
  std::shared_ptr<StaticCairoText> payment_label_;
  std::shared_ptr<StaticCairoText> payment_;
  std::shared_ptr<StaticCairoText> password_label_;
  std::shared_ptr<TextInput> password_entry_;
  std::shared_ptr<StaticCairoText> purchase_hint_;
  std::shared_ptr<StaticCairoText> purchase_prize_;
  std::shared_ptr<StaticCairoText> purchase_type_;
  std::shared_ptr<StaticCairoText> change_payment_;
  std::shared_ptr<StaticCairoText> forgotten_password_;
  std::shared_ptr<StaticCairoText> error_label_;
  std::shared_ptr<nux::HLayout> form_layout_;

  dash::PaymentPreview* payment_preview_model_;
  // do we want to type?
  std::string error_message_;

  // actions
  std::map<std::string, std::shared_ptr<nux::AbstractButton>> buttons_map_;

  // lock texture
  std::shared_ptr<IconTexture> lock_texture_;

  typedef std::unique_ptr<nux::AbstractPaintLayer> LayerPtr;
  LayerPtr details_bg_layer_;
};

}
}
}

#endif // MUSIC_PAYMENT_PREVIEW_H
