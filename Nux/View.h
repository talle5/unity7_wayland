

#ifndef ABSTRACTOBJECTBASE_H
#define ABSTRACTOBJECTBASE_H

#include "Area.h"
#include "InputArea.h"
#include "NuxCore/color/Color.h"
#include "sigc++/connection.h"

namespace nux
{
class Layout;

class View : public InputArea
{

    public:
    View();
    ~View() override;

    public:
    long ComputeContentSize() override;
    void ComputeContentPosition(float offsetX, float offsetY) override;

    virtual void EnableView();

    virtual void DisableView();

    virtual void SetEnableView(bool enable);

    [[nodiscard]] bool IsViewEnabled() const;

    virtual void ProcessDraw(GraphicsEngine &graphics_engine, bool force_draw);

    virtual void NeedSoftRedraw();
    virtual bool IsRedrawNeeded();
    virtual void DoneRedraw();

    void OverlayDrawing(GraphicsEngine &) override {}

    bool SearchInAllSubNodes(Area *bo);
    bool SearchInFirstSubNodes(Area *bo);

    void SetGeometry(const Geometry &geo) override;

    virtual bool CanBreakLayout() { return false; }

    virtual void SetTextColor(const RGBA &color);
    [[nodiscard]] virtual RGBA GetTextColor() const;

    virtual Layout *GetLayout();

    virtual bool SetLayout(Layout *layout);

    nux::SimpleSignal<void(View *, Layout *)> LayoutAdded;
    nux::SimpleSignal<void(View *, Layout *)> LayoutRemoved;

    nux::SimpleSignal<void(View *)> queue_draw;
    nux::SimpleSignal<void(Area *)> child_queue_draw;

    Area *KeyNavIteration(KeyNavDirection direction) override;
    bool AcceptKeyNavFocus() override;

    Area *FindAreaUnderMouse(const Point2D<float> &mouse_position,
                             NuxEventType event_type) override;

    Area *FindKeyFocusArea(unsigned int key_symbol, unsigned long x11_key_code,
                           unsigned long special_keys_state) override;

    protected:
    virtual void ChildViewQueuedDraw(Area *area);

    void OnChildFocusChanged(Area *child);
    sigc::connection _on_focus_changed_handler;

    virtual void Draw(GraphicsEngine &graphics_engine, bool force_draw) = 0;
    virtual void DrawContent(GraphicsEngine &graphics_engine, bool force_draw);
    virtual void PreLayoutManagement();
    virtual long PostLayoutManagement(long LayoutResult);
    virtual void PreResizeGeometry();
    virtual void PostResizeGeometry();

    void InitializeWidgets();
    void InitializeLayout();

    RGBA m_TextColor;

    virtual Layout *GetCompositionLayout();

    virtual bool SetCompositionLayout(Layout *layout);

    void RemoveLayout();
    void RemoveCompositionLayout();

    [[nodiscard]] bool IsFullRedraw() const;

    void GeometryChangePending(bool position_about_to_change, bool size_about_to_change) override;
    void GeometryChanged(bool position_has_changed, bool size_has_changed) override;

    Layout *view_layout_{nullptr};

    bool draw_cmd_queued_{false};
    bool child_draw_cmd_queued_{false};

    bool full_view_draw_cmd_;

    private:
    friend class Layout;
    friend class Area;
    friend class LayeredLayout;
    friend class Canvas;
    friend class VSplitter;
    friend class HSplitter;
};
}

#endif
