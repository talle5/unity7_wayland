

#ifndef LAYERED_LAYOUT_H
#define LAYERED_LAYOUT_H

#include "Layout.h"

namespace nux
{

class LayeredLayout : public Layout
{

    public:
    class LayeredChildProperties
    {
        public:
        LayeredChildProperties(bool expand, int x, int y, int width, int height);
        ~LayeredChildProperties();
        void Update(bool expand, int x, int y, int width, int height);

        bool m_expand;
        int m_x;
        int m_y;
        int m_width;
        int m_height;
        nux::SimpleSignal<void(Area *(bool))>::iterator m_vis_it;
    };

    using InputMode = enum {
        INPUT_MODE_ACTIVE = 0,
        INPUT_MODE_COMPOSITE

    };

    LayeredLayout();
    ~LayeredLayout() override;

    void AddLayer(Area *area, bool expand = true, int x = 0, int y = 0, int width = 0,
                  int height = 0);

    void UpdateLayer(Area *area, bool expand = true, int x = 0, int y = 0, int width = 0,
                     int height = 0);

    void RemoveLayer(Area *area);

    void SetActiveLayerN(int index_);

    int GetActiveLayerN();

    void SetActiveLayer(Area *area);

    Area *GetActiveLayer();

    void SetPaintAll(bool paint_all);

    bool GetPaintAll();

    void SetInputMode(LayeredLayout::InputMode input_mode);

    void Raise(Area *area, Area *above);

    void Lower(Area *area, Area *below);

    void RaiseTop(Area *area);

    void LowerBottom(Area *area);

    LayeredLayout::InputMode GetInputMode();

    void AddLayout(Layout *layouy, unsigned int stretch_factor = 1,
                   MinorDimensionPosition position = MINOR_POSITION_START,
                   MinorDimensionSize extend = MINOR_SIZE_FULL, float percentage = 100.0f,
                   LayoutPosition = NUX_LAYOUT_END) override;
    void AddView(Area *view, unsigned int stretch_factor = 1,
                 MinorDimensionPosition positioning = MINOR_POSITION_START,
                 MinorDimensionSize extend = MINOR_SIZE_FULL, float percentage = 100.0f,
                 LayoutPosition = NUX_LAYOUT_END) override;
    void RemoveChildObject(Area *area) override;
    void Clear() override;

    protected:
    long ComputeContentSize() override;
    void GetCompositeList(std::list<Area *> *ViewList);

    void ProcessDraw(GraphicsEngine &gfx_context, bool force_draw) override;
    Area *FindAreaUnderMouse(const Point2D<float> &mouse_position, NuxEventType event_type);

    Area *KeyNavIteration(KeyNavDirection direction) override;
    void OnLayerGeometryChanged(Area *area, Geometry geo);

    private:
    void PaintOne(Area *area, GraphicsEngine &graphics_engine, bool force_draw);
    void ChildQueueDraw(Area *area) override;
    void ChildVisibilityChanged(Area *area, bool visible);

    private:
    using AreaPropertyMap = ;
    AreaPropertyMap area_property_map_;
    int m_active_index;
    Area *m_active_area;
    bool m_paint_all;
    LayeredLayout::InputMode m_input_mode;
    bool m_child_draw_queued;
};
}

#endif
