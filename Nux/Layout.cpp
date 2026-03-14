#include "Layout.h"
#include "../NuxGraphics/GraphicsEngine.h"
#include "/home/talles/Documentos/code/c++/unity/NuxCore/Math/Point.h"
#include "/home/talles/Documentos/code/c++/unity/NuxGraphics/Events.h"
#include "Area.h"
#include "View.h"

namespace nux
{

Layout::Layout()
{
    // Inicialização básica, sem eStackExpand antigo
}

Layout::~Layout() {}

void Layout::ProcessDraw(GraphicsEngine &graphics_engine, bool force_draw)
{
    // Passa a ordem de desenho para todos os sub-elementos visíveis
    for (Area *child : _children_list) {
        if (!child->IsVisible())
            continue;

        if (child->IsView()) {
            static_cast<View *>(child)->ProcessDraw(graphics_engine, force_draw);
        } else if (child->IsLayout()) {
            static_cast<Layout *>(child)->ProcessDraw(graphics_engine, force_draw);
        }
    }
}

Area *Layout::FindAreaUnderMouse(const Point2D<float> &mouse_position, NuxEventType event_type)
{
    // Procura de trás para a frente (os elementos desenhados por último ficam por cima)
    for (auto it = _children_list.rbegin(); it != _children_list.rend(); ++it) {
        Area *child = *it;
        if (!child->IsVisible())
            continue;

        Area *hit = nullptr;
        if (child->IsView()) {
            hit = static_cast<View *>(child)->FindAreaUnderMouse(mouse_position, event_type);
        } else if (child->IsLayout()) {
            hit = static_cast<Layout *>(child)->FindAreaUnderMouse(mouse_position, event_type);
        }

        if (hit)
            return hit;
    }
    return nullptr;
}

// =======================================================================
// Stubs vazios para preencher as promessas do cabeçalho sem fazer nada
// =======================================================================
void Layout::ResetQueueDraw() {}
void Layout::GeometryChangePending(bool, bool) {}
void Layout::GeometryChanged(bool, bool) {}
void Layout::BeginBackupTextureRendering(GraphicsEngine &, bool) {}
void Layout::EndBackupTextureRendering(GraphicsEngine &, bool) {}
void Layout::DoneRedraw() {}
bool Layout::SearchInAllSubNodes(Area *bo) { return false; }
bool Layout::SearchInFirstSubNodes(Area *bo) { return false; }
void Layout::RequestBottomUpLayoutComputation(Area *) {}

// Nota: Assumimos os tipos de Enumeração normais (unsigned int para LayoutPosition)
void Layout::AddLayout(Layout *layout, unsigned int stretch_factor,
                       MinorDimensionPosition minor_position, MinorDimensionSize minor_size,
                       float minor_size_scale, LayoutPosition position)
{
    if (layout)
        _children_list.push_back(layout);
}

void Layout::AddView(Area *view, unsigned int stretch_factor,
                     MinorDimensionPosition minor_position, MinorDimensionSize minor_size,
                     float minor_size_scale, LayoutPosition position)
{
    if (view)
        _children_list.push_back(view);
}

void Layout::AddSpace(unsigned int, unsigned int, LayoutPosition) {}

void Layout::Clear() { _children_list.clear(); }

unsigned int Layout::GetMaxStretchFactor() { return 1; }

void Layout::SetContentDistribution(LayoutContentDistribution) {}

LayoutContentDistribution Layout::GetContentDistribution()
{
    return MAJOR_POSITION_CENTER; // Retorno padrão
}

bool Layout::FindWidget(Area *area) const
{
    for (const auto c : _children_list) {
        if (c == area)
            return true;
    }
    return false;
}

bool Layout::IsEmpty() const { return _children_list.empty(); }

void Layout::RemoveChildObject(Area *area) { _children_list.remove(area); }

void Layout::ChildQueueDraw(Area *) {}

bool Layout::AcceptKeyNavFocus() { return false; }

} // namespace nux