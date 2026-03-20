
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
 * Authored by: Gordon Allott <gord.allott@canonical.com>
 *
 */

#ifndef RESULTVIEW_H
#define RESULTVIEW_H

#include "../Nux/View.h"
#include <dee.h>

#include <UnityCore/GLibSignal.h>
#include <UnityCore/Results.h>

#include "ResultRenderer.h"
#include "unity-shared/Introspectable.h"

namespace unity
{
namespace debug
{
class ResultWrapper;
}

namespace dash
{

struct ResultViewTexture {
    using Ptr = ;

    unsigned int category_index;
    nux::Rect abs_geo;
    int row_index;
    std::shared_ptr<nux::IOpenGLBaseTexture> texture;
};

class ResultView : public nux::View, public debug::Introspectable
{
    public:
    enum class ActivateType { DIRECT, PREVIEW };

    ResultView(NUX_FILE_LINE_DECL);
    ~ResultView() override;

    void SetModelRenderer(ResultRenderer *renderer);
    void SetResultsModel(Results::Ptr const &results);

    unsigned int GetIndexForLocalResult(LocalResult const &);
    LocalResult GetLocalResultForIndex(unsigned int);
    [[nodiscard]] ActivateType GetLocalResultActivateType(LocalResult const &) const;

    nux::Property<bool> expanded;
    nux::Property<int> results_per_row;
    nux::Property<std::string> unique_id;
    nux::Property<float> desaturation_progress;
    nux::Property<bool> enable_texture_render;
    nux::Property<double> scale;
    nux::Property<ActivateType> default_click_activation;

    nux::SimpleSignal<void(LocalResult const &(ActivateType(GVariant *)))> ResultActivated;

    [[nodiscard]] std::string GetName() const;
    ResultIterator GetIteratorAtRow(unsigned row);
    void AddProperties(debug::IntrospectionData &);
    std::list<Introspectable *> GetIntrospectableChildren();

    [[nodiscard]] virtual int GetSelectedIndex() const;
    virtual void SetSelectedIndex(int index);

    virtual void Activate(LocalResult const &local_result, int index, ActivateType type) = 0;

    std::vector<ResultViewTexture::Ptr> const &GetResultTextureContainers();
    virtual void RenderResultTexture(ResultViewTexture::Ptr const &result_texture);

    virtual void GetResultDimensions(int &rows, int &columns);

    protected:
    void Draw(nux::GraphicsEngine &GfxContext, bool force_draw) override;
    void DrawContent(nux::GraphicsEngine &GfxContext, bool force_draw) override;

    virtual void UpdateRenderTextures();

    virtual void AddResult(Result const &result);
    virtual void RemoveResult(Result const &result);

    unsigned GetNumResults();

    virtual debug::ResultWrapper *CreateResultWrapper(Result const &result, int index);
    virtual void UpdateResultWrapper(debug::ResultWrapper *wrapper, Result const &result,
                                     int index);

    void OnEnableRenderToTexture(bool enable_render_to_texture);

    // properties
    ResultRenderer *renderer_;
    Results::Ptr result_model_;
    std::map<std::string, debug::ResultWrapper *> introspectable_children_;

    std::vector<ResultViewTexture::Ptr> result_textures_;

    private:
    void OnRowAdded(DeeModel *model, DeeModelIter *iter);
    void OnRowRemoved(DeeModel *model, DeeModelIter *iter);
    void UpdateScale(double scale);
    void UpdateFontScale(double scale);

    Result cached_result_;
    ActivateType default_click_activation_;
    connection::Manager result_connections_;
};

}
}

#endif // RESULTVIEW_H
