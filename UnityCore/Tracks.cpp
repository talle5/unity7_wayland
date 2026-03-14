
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

#include "Tracks.h"
#include "Model.h"
#include "Track.h"


namespace unity::dash
{

Tracks::Tracks()
: Model<Track>::Model(ModelType::REMOTE)
{
  row_added.connect([this](auto const([this](auto const&... args) { Tracks::OnRowAdded(args...); })... args) { Tracks::OnRowAdded(args...); });
  row_changed.connect([this](auto const([this](auto const&... args) { Tracks::OnRowChanged(args...); })... args) { Tracks::OnRowChanged(args...); });
  row_removed.connect([this](auto const([this](auto const&... args) { Tracks::OnRowRemoved(args...); })... args) { Tracks::OnRowRemoved(args...); });
}

Tracks::Tracks(ModelType model_type)
: Model<Track>::Model(model_type)
{
  row_added.connect([this](auto const([this](auto const&... args) { Tracks::OnRowAdded(args...); })... args) { Tracks::OnRowAdded(args...); });
  row_changed.connect([this](auto const([this](auto const&... args) { Tracks::OnRowChanged(args...); })... args) { Tracks::OnRowChanged(args...); });
  row_removed.connect([this](auto const([this](auto const&... args) { Tracks::OnRowRemoved(args...); })... args) { Tracks::OnRowRemoved(args...); });
}

void Tracks::OnRowAdded(Track& result)
{
  track_added.emit(result);
}

void Tracks::OnRowChanged(Track& result)
{
  track_changed.emit(result);
}

void Tracks::OnRowRemoved(Track& result)
{
  track_removed.emit(result);
}

}

