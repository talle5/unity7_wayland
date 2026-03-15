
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

#ifndef UNITY_RESULT_H
#define UNITY_RESULT_H

#include "../NuxCore/ModernSignals.h"

#include "ModelRowAdaptor.h"
#include "Variant.h"


namespace unity::dash
{

/* This class represents a DeeModelIter for a ResultsModel
 * It's slightly chunky, but that is because it's optimized to be stack-allocated
 * as it is not expected to be kept by the views, rather views can easily attach
 * a "renderer" to the iter, so when the changed or removed signals are called,
 * the view can easily find which widget/view belongs to this iter.
 */
class Result : public RowAdaptorBase
{
    public:
    Result(DeeModel *model, DeeModelIter *iter, DeeModelTag *tag);

    Result(Result const &other);
    Result &operator=(Result const &other);

    nux::Property<std::string> uri;
    nux::Property<std::string> icon_hint;
    nux::Property<unsigned> category_index;
    nux::Property<unsigned> result_type;
    nux::Property<std::string> mimetype;
    nux::Property<std::string> name;
    nux::Property<std::string> comment;
    nux::Property<std::string> dnd_uri;
    nux::Property<std::map<std::string, glib::Variant>> hints;

    protected:
    [[nodiscard]] virtual std::string GetURI() const;
    [[nodiscard]] virtual std::string GetIconHint() const;
    [[nodiscard]] virtual unsigned GetCategoryIndex() const;
    [[nodiscard]] virtual unsigned GetResultType() const;
    [[nodiscard]] virtual std::string GetMimeType() const;
    [[nodiscard]] virtual std::string GetName() const;
    [[nodiscard]] virtual std::string GetComment() const;
    [[nodiscard]] virtual std::string GetDndURI() const;
    [[nodiscard]] virtual std::map<std::string, glib::Variant> GetHints() const;

    private:
    void SetupGetters();
};

class LocalResult
{
    public:
    LocalResult();
    LocalResult(LocalResult const &other);
    LocalResult(Result const &other);

    LocalResult &operator=(LocalResult const &rhs);
    bool operator==(LocalResult const &rhs) const;
    bool operator!=(LocalResult const &rhs) const;

    LocalResult &operator=(Result const &rhs);

    std::string uri;
    std::string icon_hint;
    unsigned category_index;
    unsigned result_type;
    std::string mimetype;
    std::string name;
    std::string comment;
    std::string dnd_uri;
    std::map<std::string, glib::Variant> hints;

    void clear();
    [[nodiscard]] bool empty() const;

    [[nodiscard]] std::vector<glib::Variant> Variants() const;
    [[nodiscard]] glib::Variant Variant() const;
    static LocalResult FromVariant(glib::Variant const &v);
};

}


#endif
