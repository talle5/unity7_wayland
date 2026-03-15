#include "View.h"
#include "../NuxCore/Math/Point.h"
#include "../NuxGraphics/Events.h"
#include "Area.h"
#include "Layout.h"
#include "../NuxCore/Rect.h"

namespace nux
{
    View::View() : m_TextColor(1.0f, 1.0f, 1.0f, 1.0f), full_view_draw_cmd_(false)
    {
    }

    View::~View()
    {
        // Texturas de backup removidas. O GTK4 gere o cache de widgets.
        RemoveLayout();
    }

    long View::ComputeContentSize()
    {
        if (view_layout_)
        {
            PreLayoutManagement();
            long ret = view_layout_->ComputeContentSize();
            PostLayoutManagement(ret);
            return ret; // Simplificado: repassa o resultado do layout
        }
        PreLayoutManagement();
        return PostLayoutManagement(1
            | 2); // 1 e 2 são as flags antigas para CompliantWidth/Height
    }

    void View::ComputeContentPosition(float offsetX, float offsetY)
    {
        if (view_layout_)
        {
            view_layout_->SetBaseX(GetBaseX());
            view_layout_->SetBaseY(GetBaseY());
            view_layout_->ComputeContentPosition(offsetX, offsetY);
        }
    }

    void View::PreLayoutManagement()
    {
        if (view_layout_)
            view_layout_->SetGeometry(GetGeometry());
    }

    long View::PostLayoutManagement(long LayoutResult)
    {
        if (view_layout_)
        {
            if (!view_layout_->IsEmpty())
                Area::SetGeometry(view_layout_->GetGeometry());
        }
        return LayoutResult;
    }

    void View::PreResizeGeometry()
    {
    }

    void View::PostResizeGeometry()
    {
    }

    // =========================================================================
    // O CORAÇÃO DO DESENHO (Limpo das matrizes antigas e FBOs manuais)
    // =========================================================================
    void View::ProcessDraw(GraphicsEngine& graphics_engine, bool force_draw)
    {
        full_view_draw_cmd_ = false;

        // Apenas passamos a ordem de desenho para a frente.
        // O Unity 7 fará o override do Draw() e DrawContent() nas classes filhas.
        if (force_draw || draw_cmd_queued_)
        {
            draw_cmd_queued_ = true;
            full_view_draw_cmd_ = true;

            Draw(graphics_engine, force_draw);
            DrawContent(graphics_engine, force_draw);
        }
        else if (update_backup_texture_)
        {
            DrawContent(graphics_engine, false);
        }

        if (view_layout_)
        {
            view_layout_->ResetQueueDraw();
        }

        draw_cmd_queued_ = false;
        child_draw_cmd_queued_ = false;
        full_view_draw_cmd_ = false;
        update_backup_texture_ = false;
    }

    void View::Draw(GraphicsEngine&, bool)
    {
    }

    void View::DrawContent(GraphicsEngine&, bool)
    {
    }

    bool View::IsRedrawNeeded() { return draw_cmd_queued_; }

    bool View::IsFullRedraw() const { return full_view_draw_cmd_; }

    void View::DoneRedraw()
    {
        draw_cmd_queued_ = false;
        if (view_layout_)
        {
            view_layout_->DoneRedraw();
        }
    }

    Layout* View::GetLayout() { return view_layout_; }

    Layout* View::GetCompositionLayout() { return GetLayout(); }

    bool View::SetLayout(Layout* layout)
    {
        if ((layout) == nullptr)
            return false;

        // Assumimos que o objecto é um layout válido
        if (view_layout_ == layout)
            return true;

        Area* parent = layout->GetParentObject();

        if (parent == this)
        {
            return false;
        }
        else if (parent != nullptr)
        {
            return false; // Já tem pai
        }

        if (view_layout_)
        {
            LayoutRemoved.emit(this, view_layout_);
            view_layout_->UnParentObject();
        }
        layout->SetParentObject(this);
        view_layout_ = layout;
        LayoutAdded.emit(this, view_layout_);

        view_layout_->queue_draw.connect([this](auto const&... args) { View::ChildViewQueuedDraw(args...); });
        view_layout_->child_queue_draw.connect([this](auto const&... args) { View::ChildViewQueuedDraw(args...); });
        return true;
    }

    void View::ChildViewQueuedDraw(Area* area)
    {
        if (child_draw_cmd_queued_)
            return;
        child_draw_cmd_queued_ = true;
        child_queue_draw.emit(area);
    }

    void View::OnChildFocusChanged(Area* child) { ChildFocusChanged.emit(child); }

    bool View::SetCompositionLayout(Layout* layout) { return SetLayout(layout); }

    void View::RemoveLayout()
    {
        if ((view_layout_) == nullptr)
            return;
        view_layout_->UnParentObject();
        view_layout_ = nullptr;
    }

    void View::RemoveCompositionLayout() { RemoveLayout(); }

    bool View::SearchInAllSubNodes(Area* bo)
    {
        if (view_layout_)
            return view_layout_->SearchInAllSubNodes(bo);
        return false;
    }

    bool View::SearchInFirstSubNodes(Area* bo)
    {
        if (view_layout_)
            return view_layout_->SearchInFirstSubNodes(bo);
        return false;
    }

    void View::SetGeometry(const Geometry& geo)
    {
        Area::SetGeometry(geo.x, geo.y, geo.width, geo.height);
        ComputeContentSize();
        PostResizeGeometry();
    }

    // CORREÇÃO: Consistência entre RGBA no header e CPP
    void View::SetTextColor(const RGBA& color) { m_TextColor = color; }
    RGBA View::GetTextColor() const { return m_TextColor; }

    void View::EnableView() { view_enabled_ = true; }

    void View::DisableView() { view_enabled_ = false; }

    void View::SetEnableView(bool enable)
    {
        if (enable)
            EnableView();
        else
            DisableView();
    }

    bool View::IsViewEnabled() const { return view_enabled_; }

    void View::GeometryChangePending(bool, bool)
    {
    }

    void View::GeometryChanged(bool, bool)
    {
    }

    Area* View::FindAreaUnderMouse(const Point2D<float>& mouse_position, NuxEventType event_type)
    {
        bool mouse_inside = TestMousePointerInclusionFilterMouseWheel(mouse_position, event_type);

        if (mouse_inside == false)
            return nullptr;

        if (view_layout_)
        {
            Area* view = view_layout_->FindAreaUnderMouse(mouse_position, event_type);
            if (view)
                return view;
        }

        if ((event_type == NUX_MOUSE_WHEEL) && (!AcceptMouseWheelEvent()))
            return nullptr;
        return this;
    }

    Area* View::FindKeyFocusArea(unsigned int key_symbol, unsigned long x11_key_code,
                                 unsigned long special_keys_state)
    {
        if (has_key_focus_)
        {
            return this;
        }
        else if (next_object_to_key_focus_area_)
        {
            return next_object_to_key_focus_area_->FindKeyFocusArea(key_symbol, x11_key_code,
                                                                    special_keys_state);
        }
        return nullptr;
    }

    Area* View::KeyNavIteration(KeyNavDirection direction)
    {
        if (next_object_to_key_focus_area_)
            return nullptr;
        if (IsVisible() == false)
            return nullptr;

        if (AcceptKeyNavFocus())
        {
            return this;
        }
        else if (view_layout_)
        {
            return view_layout_->KeyNavIteration(direction);
        }

        return nullptr;
    }

    bool View::AcceptKeyNavFocus() { return true; }

    void View::NeedSoftRedraw()
    {
    }
} // namespace nux
