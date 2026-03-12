

#include "LayeredLayout.h"

#include <GL/gl.h>
#include <epoxy/gl_generated.h>
#include <cmath>

namespace nux
{
LayeredLayout::LayeredChildProperties::LayeredChildProperties(bool expand, int x, int y, int width,
                                                              int height)
    : m_expand(expand), m_x(x), m_y(y), m_width(width), m_height(height)
{
}

LayeredLayout::LayeredChildProperties::~LayeredChildProperties() = default;

void LayeredLayout::LayeredChildProperties::Update(bool expand, int x, int y, int width,
                                                   int height)
{
    m_expand = expand;
    m_x      = x;
    m_y      = y;
    m_width  = width;
    m_height = height;
}

(LayeredLayout);

LayeredLayout::LayeredLayout())
    : Layout(), m_active_index(0), m_active_area(nullptr),
      m_paint_all(false), m_input_mode(LayeredLayout::INPUT_MODE_ACTIVE),
      m_child_draw_queued(false)
{
    m_ContentStacking = eStackLeft;
    child_queue_draw.connect([this](auto const([this](auto const&... args) { LayeredLayout::ChildQueueDraw(args...); })... args) { LayeredLayout::ChildQueueDraw(args...); });
}

LayeredLayout::~LayeredLayout() {}

void LayeredLayout::GetCompositeList(std::list<Area *> *ViewList)
{
    std::list<Area *>::iterator it;

    for (it = _layout_element_list.begin(); it != _layout_element_list.end(); it++) {
        if ((*it)->IsView()) {
        View *ic = static_cast<\1>(\2);
        ViewList->push_back(ic);
        } else if ((*it)->IsLayout()) {
        Layout *layout = static_cast<\1>(\2);
        layout->GetCompositeList(ViewList);
        }
    }
}

long LayeredLayout::ComputeContentSize()
{
    nux::Geometry base = GetGeometry();
    std::list<Area *>::iterator it;
    int total_max_width  = 0;
    int total_max_height = 0;
    int ret              = 0;

    for (it = _layout_element_list.begin(); it != _layout_element_list.end(); ++it) {
        Area *area = *it;
        std::shared_ptr<LayeredChildProperties> props;
        Geometry geo = base;

        AreaPropertyMap::iterator prop_it = area_property_map_.find(area);
        if (prop_it != area_property_map_.end()) {
            props = prop_it->second;
        } else {
            props = 0;
        }

        if (props && props->m_expand) {
            int max_width, max_height;



            max_width
                = base.width >= area->GetMinimumWidth() ? base.width : area->GetMinimumWidth();
            max_height
                = base.height >= area->GetMinimumHeight() ? base.height : area->GetMinimumHeight();

            geo.width  = max_width;
            geo.height = max_height;

            total_max_width  = total_max_width >= max_width ? total_max_width : max_width;
            total_max_height = total_max_height >= max_height ? total_max_height : max_height;
        } else if (props) {
            geo.x      = base.x + props->m_x;
            geo.y      = base.y + props->m_y;
            geo.width  = props->m_width;
            geo.height = props->m_height;
        }

        (*it)->SetGeometry(geo);
        (*it)->ComputeContentSize();
    }

    SetBaseSize(total_max_width, total_max_height);

    if (base.width < total_max_width)
        ret |= eLargerWidth;
    else
        ret |= eCompliantWidth;

    if (base.height < total_max_height)
        ret |= eLargerHeight;
    else
        ret |= eCompliantHeight;

    return ret;
}

void LayeredLayout::PaintOne(Area *_area, GraphicsEngine &graphics_engine, bool force_draw)
{
    if (_area->IsView()) {
        View *ic = static_cast<\1>(\2);
        ic->ProcessDraw(graphics_engine, force_draw);
    } else if (_area->IsLayout()) {
        Layout *layout = static_cast<\1>(\2);
        layout->ProcessDraw(graphics_engine, force_draw);
    }
}

void LayeredLayout::ProcessDraw(GraphicsEngine &graphics_engine, bool force_draw)
{
    Geometry base = GetGeometry();
    graphics_engine.PushClippingRectangle(base);

    if (m_paint_all) {
        std::list<Area *>::iterator it, eit = _layout_element_list.end();
        unsigned int alpha = 0, src = 0, dest = 0;

        graphics_engine.GetRenderStates().GetBlend(alpha, src, dest);
        graphics_engine.GetRenderStates().SetBlend(true, GL_ONE, GL_ONE_MINUS_SRC_ALPHA);

        nux::GetPainter().PaintBackground(graphics_engine, base);
        nux::GetPainter().PushBackgroundStack();

        for (it = _layout_element_list.begin(); it != eit; ++it) {
            if ((*it)->IsVisible())
                PaintOne(static_cast<Area *>(*it), graphics_engine, true);
        }

        nux::GetPainter().PopBackgroundStack();

        graphics_engine.GetRenderStates().SetBlend(alpha, src, dest);

        m_child_draw_queued = false;
    } else if (m_active_area && m_active_area->IsVisible()) {
        PaintOne(m_active_area, graphics_engine, force_draw);
    }

    graphics_engine.PopClippingRectangle();
    draw_cmd_queued_ = false;
}

Area *LayeredLayout::FindAreaUnderMouse(const Point2D<float> &mouse_position,
                                        NuxEventType event_type)
{
    if (m_active_area == nullptr)
        return nullptr;

    bool mouse_inside
        = m_active_area->TestMousePointerInclusionFilterMouseWheel(mouse_position, event_type);

    if (mouse_inside == false)
        return nullptr;

    if (m_input_mode == INPUT_MODE_ACTIVE) {
        if (m_active_area && m_active_area->GetInputEventSensitivity()
            && m_active_area->GetInputEventSensitivity())
            return m_active_area->FindAreaUnderMouse(mouse_position, event_type);
    } else {
        std::list<Area *>::reverse_iterator it, eit = _layout_element_list.rend();

        for (it = _layout_element_list.rbegin(); it != eit; ++it) {
            Area *area = (*it);

            if (area->IsVisible() && area->GetInputEventSensitivity()) {
                return m_active_area->FindAreaUnderMouse(mouse_position, event_type);
            }
        }
    }

    return nullptr;
}

void LayeredLayout::AddLayout(Layout *layout, unsigned int ,
                              MinorDimensionPosition ,
                              MinorDimensionSize , float ,
                              LayoutPosition )
{ AddLayer(layout); }

void LayeredLayout::AddView(Area *view, unsigned int ,
                            MinorDimensionPosition ,
                            MinorDimensionSize , float ,
                            LayoutPosition )
{ AddLayer(view); }

void LayeredLayout::RemoveChildObject(Area *area) { RemoveLayer(area); }

void LayeredLayout::Clear()
{
    m_active_index = 0;
    m_active_area  = nullptr;

    Layout::Clear();
}

void LayeredLayout::ChildQueueDraw(Area * ) { m_child_draw_queued = true; }

void LayeredLayout::ChildVisibilityChanged(Area * , bool ) {}




void LayeredLayout::AddLayer(Area *area, bool expand, int x, int y, int width, int height)
{

    if ((area) == nullptr)
        return;

    if ((area->GetParentObject()) != nullptr)
        return;

    std::shared_ptr<LayeredChildProperties> props(
        new LayeredChildProperties(expand, x, y, width, height));

    AreaPropertyMap::iterator it = area_property_map_.find(area);
    if (it != area_property_map_.end()) {
        area_property_map_.erase(it);
    }
    area_property_map_[area] = props;

    if (!m_active_area) {
        m_active_area = area;
    }

    props->m_vis_it = area->OnVisibleChanged.connect(
        [this](auto const([this](auto const&... args) { LayeredLayout::ChildVisibilityChanged(args...); })... args) { LayeredLayout::ChildVisibilityChanged(args...); });

    if (area->IsLayout())
        Layout::AddLayout(static_cast<Layout *>(area));
    else
        Layout::AddView(area);
}

void LayeredLayout::UpdateLayer(Area *area, bool expand, int x, int y, int width, int height)
{
    std::shared_ptr<LayeredChildProperties> props;

    if ((area) == nullptr)
        return;

    AreaPropertyMap::iterator it = area_property_map_.find(area);
    if (it != area_property_map_.end()) {
        props = it->second;
    } else {
        props = 0;
    }

    if (props == 0)
        return;

    props->Update(expand, x, y, width, height);
}

void LayeredLayout::RemoveLayer(Area *area)
{
    if (area == nullptr)
        return;

    std::shared_ptr<LayeredChildProperties> props;

    AreaPropertyMap::iterator prop_it = area_property_map_.find(area);
    if (prop_it != area_property_map_.end()) {
        props = prop_it->second;
    } else {
        return;
    }

    (*props->m_vis_it).disconnect();
    area_property_map_.erase(prop_it);

    if (m_active_area == area) {
        std::list<Area *>::iterator it, eit = _layout_element_list.end();

        int index      = 0;
        m_active_index = 0;
        m_active_area  = nullptr;
        for (it = _layout_element_list.begin(); it != eit; ++it, ++index) {
            if (*it != area) {
                m_active_area  = static_cast<Area *>(*it);
                m_active_index = index;
                break;
            }
        }
    }

    Layout::RemoveChildObject(area);
}

void LayeredLayout::SetActiveLayerN(int index_)
{
    std::list<Area *>::iterator it, eit = _layout_element_list.end();
    int i = 0;

    if (!((unsigned int)index_ < _layout_element_list.size()))
        return;

    if (index_ == m_active_index)
        return;

    m_active_index = index_;
    m_active_area  = nullptr;

    for (it = _layout_element_list.begin(); it != eit; ++it) {
        if (i == m_active_index && !m_active_area) {
            m_active_area = static_cast<Area *>(*it);
        }

        if ((*it)->IsView()) {
            static_cast<View *>(*it)->
        } else if ((*it)->IsLayout()) {
            static_cast<Layout *>(*it)->
        }

        i++;
    }
}

int LayeredLayout::GetActiveLayerN() { return m_active_index; }

void LayeredLayout::SetActiveLayer(Area *area)
{
    std::list<Area *>::iterator it, eit = _layout_element_list.end();
    int i = 0;

    for (it = _layout_element_list.begin(); it != eit; ++it) {
        Area *a = static_cast<Area *>(*it);

        if (area == a) {
            SetActiveLayerN(i);
            return;
        }
        i++;
    }
    nuxDebugMsg("[LayeredLayout::LowerBottom] Area(%p) is not a child of "
                "LayeredLayout(%p)",
                area, this);
}

void LayeredLayout::OnLayerGeometryChanged(Area *area, Geometry geo)
{

    if (area && (area == m_active_area)) {
        SetGeometry(geo);
    }
}

Area *LayeredLayout::GetActiveLayer() { return m_active_area; }

void LayeredLayout::SetPaintAll(bool paint_all)
{
    if (m_paint_all == paint_all)
        return;

    m_paint_all = paint_all;
}

bool LayeredLayout::GetPaintAll() { return m_paint_all; }

void LayeredLayout::SetInputMode(LayeredLayout::InputMode input_mode)
{
    if (m_input_mode == input_mode)
        return;

    m_input_mode = input_mode;
}

LayeredLayout::InputMode LayeredLayout::GetInputMode() { return m_input_mode; }

void LayeredLayout::Raise(Area *area, Area *above)
{
    std::list<Area *>::iterator it, eit = _layout_element_list.end();
    std::list<Area *>::iterator area_it  = eit;
    std::list<Area *>::iterator above_it = eit;

    if ((area) == nullptr)
        return;
    if ((above) == nullptr)
        return;

    for (it = _layout_element_list.begin(); it != eit; ++it) {
        if (above == (*it))
            above_it = it;
        else if (area == (*it))
            area_it = it;
    }

    if (area_it == eit) {
        nuxDebugMsg("[LayeredLayout::Raise] Area %p is not a valid layer", area);
        return;
    }
    if (above_it == eit) {
        nuxDebugMsg("[LayeredLayout::Raise] Area %p is not a valid layer", above);
        return;
    }

    _layout_element_list.erase(area_it);
    _layout_element_list.insert(++above_it, area);
}

void LayeredLayout::Lower(Area *area, Area *below)
{
    std::list<Area *>::iterator it, eit = _layout_element_list.end();
    std::list<Area *>::iterator area_it  = eit;
    std::list<Area *>::iterator below_it = eit;

    if ((area) == nullptr)
        return;
    if ((below) == nullptr)
        return;

    for (it = _layout_element_list.begin(); it != eit; ++it) {
        if (below == (*it))
            below_it = it;
        else if (area == (*it))
            area_it = it;
    }

    if (area_it == eit) {
        nuxDebugMsg("[LayeredLayout::Lower] Area %p is not a valid layer", area);
        return;
    }
    if (below_it == eit) {
        nuxDebugMsg("[LayeredLayout::Lower] Area %p is not a valid layer", below);
        return;
    }

    _layout_element_list.erase(area_it);
    _layout_element_list.insert(below_it, area);
}

void LayeredLayout::RaiseTop(Area *area)
{
    std::list<Area *>::iterator it, eit = _layout_element_list.end();
    std::list<Area *>::iterator area_it = eit;

    if ((area) == nullptr)
        return;

    for (it = _layout_element_list.begin(); it != eit; ++it) {
        if (area == (*it))
            area_it = it;
    }

    if (area_it == eit) {
        nuxDebugMsg("[LayeredLayout::RaiseTop] Area %p is not a valid layer", area);
        return;
    }

    _layout_element_list.erase(area_it);
    _layout_element_list.insert(eit, area);
}

void LayeredLayout::LowerBottom(Area *area)
{
    std::list<Area *>::iterator it, eit = _layout_element_list.end();
    std::list<Area *>::iterator area_it = eit;

    if ((area) == nullptr)
        return;

    for (it = _layout_element_list.begin(); it != eit; ++it) {
        if (area == (*it))
            area_it = it;
    }

    if (area_it == eit) {
        nuxDebugMsg("[LayeredLayout::LowerBottom] Area %p is not a valid layer", area);
        return;
    }

    _layout_element_list.erase(area_it);
    _layout_element_list.insert(_layout_element_list.begin(), area);
}

Area *LayeredLayout::KeyNavIteration(KeyNavDirection direction)
{
    if (m_active_area == nullptr)
        return nullptr;

    if (m_active_area->IsVisible() == false)
        return nullptr;

    if (next_object_to_key_focus_area_) {
        return nullptr;
    } else {
        return m_active_area->KeyNavIteration(direction);
    }

    return nullptr;
}
}
