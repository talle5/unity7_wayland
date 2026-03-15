
/*
 * Copyright (C) 2011-2013 Canonical Ltd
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
 *              Marco Trevisan <marco.trevisan@canonical.com>
 */

#include "Results.h"
#include "Model.h"


namespace unity::dash
{

Results::Results()
: Results(ModelType::REMOTE_SHARED)
{}

Results::Results(ModelType model_type)
  : Model<Result>::Model(model_type)
{
  row_added.connect([this](Result const& r) { result_added.emit(r); });
  row_changed.connect([this](Result const& r) { result_changed.emit(r); });
  row_removed.connect([this](Result const& r) { result_removed.emit(r); });
}

ResultIterator Results::begin()
{
  return {model(), dee_model_get_first_iter(model()), GetTag()};
}

ResultIterator Results::end()
{
  return {model(), dee_model_get_last_iter(model()), GetTag()};
}

}

