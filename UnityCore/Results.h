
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

#ifndef UNITY_RESULTS_H
#define UNITY_RESULTS_H

#include <memory>

#include "Model.h"
#include "ModelIterator.h"
#include "Result.h"

namespace unity
{
namespace dash
{

typedef ModelIterator<Result> ResultIterator;

class Results : public Model<Result>
{
    public:
    typedef std::shared_ptr<Results> Ptr;

    Results();
    Results(ModelType model_type);

    ResultIterator begin();
    ResultIterator end();

    nux::SimpleSignal<void(Result const &)> result_added;
    nux::SimpleSignal<void(Result const &)> result_changed;
    nux::SimpleSignal<void(Result const &)> result_removed;
};

}
}

#endif
