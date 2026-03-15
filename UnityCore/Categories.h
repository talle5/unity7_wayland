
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

#ifndef UNITY_CATEGORIES_H
#define UNITY_CATEGORIES_H

#include <memory>

#include "Category.h"
#include "Model.h"

namespace unity::dash
{

class Categories : public Model<Category>
{
    public:
    using Ptr = std::shared_ptr<Categories>;

    Categories() : Categories(REMOTE) {}

    Categories(ModelType model_type) : Model<Category>::Model(model_type) {}

    nux::SimpleSignal<void(Category const &)> category_added;
    nux::SimpleSignal<void(Category const &)> category_changed;
    nux::SimpleSignal<void(Category const &)> category_removed;
};

}

#endif
