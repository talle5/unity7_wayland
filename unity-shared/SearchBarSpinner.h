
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
 * Authored by: Neil Jagdish Patel <neil.patel@canonical.com>
 */

#ifndef SEARCH_BAR_SPINNER_H
#define SEARCH_BAR_SPINNER_H


#include "../Nux/View.h"
#include "../NuxCore/Math/Matrix4.h"
#include <UnityCore/GLibSource.h>
#include "unity-shared/Introspectable.h"

namespace unity
{

enum SpinnerState
{
  STATE_READY,
  STATE_SEARCHING,
  STATE_CLEAR
};

class SearchBarSpinner : public unity::debug::Introspectable, public nux::View
{
  
public:
  SearchBarSpinner();

  nux::Property<double> scale;

  void Draw(nux::GraphicsEngine& GfxContext, bool force_draw) override;
  void DrawContent(nux::GraphicsEngine& GfxContext, bool force_draw) override;

  void SetState(SpinnerState state);
  [[nodiscard]] SpinnerState GetState() const;

  void SetSpinnerTimeout(int timeout);

protected:
  // Introspectable methods
  [[nodiscard]] std::string GetName() const override;
  void AddProperties(debug::IntrospectionData&) override;

  // Key navigation
  bool AcceptKeyNavFocus() override;

private:
  bool OnFrameTimeout();
  void UpdateScale(double);

  SpinnerState state_{STATE_READY};

  std::shared_ptr<nux::IOpenGLBaseTexture> magnify_;
  std::shared_ptr<nux::IOpenGLBaseTexture> circle_;
  std::shared_ptr<nux::IOpenGLBaseTexture> close_;
  std::shared_ptr<nux::IOpenGLBaseTexture> spin_;

  std::unique_ptr<Source>spinner_timeout_;
  std::unique_ptr<Source>frame_timeout_;
  int search_timeout_{-1};

  nux::Matrix4 rotate_;
  float rotation_{0.0f};
};

}

#endif
