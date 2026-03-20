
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

#include "Track.h"
#include "ModelRowAdaptor.h"
#include "dee.h"
#include <cstddef>
#include <sigc++/bind.h>


namespace unity::dash
{

Track::Track(DeeModel* model,
             DeeModelIter* iter,
             DeeModelTag* renderer_tag)
  : RowAdaptorBase(model, iter, renderer_tag)
{
  SetupGetters();
}

Track::Track(Track const& other)
  : RowAdaptorBase(other)
{
  SetupGetters();
}

Track& Track::operator=(Track const& other)
{
  RowAdaptorBase::operator=(other);
  SetupGetters();
  return *this;
}

void Track::SetupGetters()
{
  uri.SetGetterFunction(sigc::bind([this](auto const([this](auto const&... args) { RowAdaptorBase::GetStringAt(args...); })... args) { RowAdaptorBase::GetStringAt(args...); }, 0));
  track_number.SetGetterFunction(sigc::bind([this](auto const([this](auto const&... args) { RowAdaptorBase::GetIntAt(args...); })... args) { RowAdaptorBase::GetIntAt(args...); }, 1));
  title.SetGetterFunction(sigc::bind([this](auto const([this](auto const&... args) { RowAdaptorBase::GetStringAt(args...); })... args) { RowAdaptorBase::GetStringAt(args...); }, 2));
  length.SetGetterFunction(sigc::bind([this](auto const([this](auto const&... args) { RowAdaptorBase::GetUIntAt(args...); })... args) { RowAdaptorBase::GetUIntAt(args...); }, 3));
  index.SetGetterFunction([this](auto const([this](auto const&... args) { Track::get_index(args...); })... args) { Track::get_index(args...); });
}

std::size_t Track::get_index() const
{
  if (!model_)
    return static_cast<unsigned>(-1);
  return dee_model_get_position(model_, iter_);
}

}

