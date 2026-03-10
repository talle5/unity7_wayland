

#ifndef LAYOUT_H
#define LAYOUT_H
#include "Area.h"

namespace nux
{

using LayoutPosition = enum { NUX_LAYOUT_BEGIN = 0, NUX_LAYOUT_END = 0x7fffffff };

class Layout : public Area
{

    public:
    Layout();
    ~Layout() override;

    virtual void AddLayout(Layout *, unsigned int stretchFactor = 1,
                           MinorDimensionPosition    = MINOR_POSITION_START,
                           MinorDimensionSize extend = MINOR_SIZE_FULL, float percentage = 100.0f,
                           LayoutPosition = NUX_LAYOUT_END);

    virtual void AddView(Area *baseobject, unsigned int stretchFactor = 1,
                         MinorDimensionPosition positioning = MINOR_POSITION_START,
                         MinorDimensionSize extend = MINOR_SIZE_FULL, float percentage = 100.0f,
                         LayoutPosition index = NUX_LAYOUT_END);
    virtual void AddSpace(unsigned int width, unsigned int stretchFactor = 0,
                          LayoutPosition index = NUX_LAYOUT_END);

    virtual void Clear();

    void SetLeftAndRightPadding(int padding);

    void SetLeftAndRightPadding(int left, int right);

    void SetTopAndBottomPadding(int padding);

    void SetTopAndBottomPadding(int top, int bottom);

    void SetPadding(int top_bottom_padding, int left_right_padding);

    virtual unsigned int GetMaxStretchFactor();
    unsigned int GetMinStretchFactor();
    unsigned int GetNumStretchFactor(unsigned int sf);

    [[nodiscard]] int GetContentWidth() const { return m_contentWidth; };

    [[nodiscard]] int GetContentHeight() const { return m_contentHeight; };

    void SetHorizontalExternalMargin(int m);

    void SetVerticalExternalMargin(int m);

    void SetPadding(int top, int right, int bottom, int left);

    void SetPadding(int padding);

    [[nodiscard]] int GetLeftPadding() const;
    [[nodiscard]] int GetRightPadding() const;
    [[nodiscard]] int GetTopPadding() const;
    [[nodiscard]] int GetBottomPadding() const;

    public:
    virtual void GetCompositeList(std::list<Area *> *) {}
    virtual void Draw() {}

    void DoneRedraw();

    bool SearchInAllSubNodes(Area *bo);
    bool SearchInFirstSubNodes(Area *bo);

    Area *FindAreaUnderMouse(const Point2D<float> &mouse_position, NuxEventType event_type) override;

    virtual void ProcessDraw(GraphicsEngine &graphics_engine, bool force_draw);

    bool IsQueuedForDraw();

    bool ChildQueuedForDraw();

    virtual void SetContentDistribution(LayoutContentDistribution stacking_order);
    virtual LayoutContentDistribution GetContentDistribution();

    virtual bool FindWidget(Area *WidgetObject) const;
    [[nodiscard]] virtual bool IsEmpty() const;

    virtual void RemoveChildObject(Area *);

    void RequestBottomUpLayoutComputation(Area *bo_initiator) override;

    std::list<Area *> &GetChildren() { return _layout_element_list; }

    virtual void ChildQueueDraw(Area *area);

    sigc::signal<void, Layout *> queue_draw;
    sigc::signal<void, Area *> child_queue_draw;
    sigc::signal<void, Layout *, Area *> ViewAdded;
    sigc::signal<void, Layout *, Area *> ViewRemoved;

    virtual void ResetQueueDraw();

    protected:
    void BeginBackupTextureRendering(GraphicsEngine &graphics_engine, bool force_draw);
    void EndBackupTextureRendering(GraphicsEngine &graphics_engine, bool force_draw);

    void GeometryChangePending(bool position_about_to_change, bool size_about_to_change) override;
    void GeometryChanged(bool position_has_changed, bool size_has_changed) override;

    virtual bool AcceptKeyNavFocus();

    bool draw_cmd_queued_;
    bool child_draw_cmd_queued_;

    Size m_ContentSize;
    int m_contentWidth;
    int m_contentHeight;

    int m_fittingWidth;
    int m_fittingHeight;

    int space_between_children_;
    int top_padding_;
    int bottom_padding_;
    int left_padding_;
    int right_padding_;

    std::list<Area *> _layout_element_list;

    std::string m_name;

    LayoutContentDistribution m_ContentStacking;
};

class SpaceLayout : public Layout
{

    public:
    SpaceLayout() : Layout() {};

    SpaceLayout(int minWidth, int maxWidth, int minHeight, int maxHeight) : Layout()
    {
        SetMinimumSize(minWidth, minHeight);
        SetMaximumSize(maxWidth, maxHeight);
    };

    ~SpaceLayout() override = default;

    bool FindWidget(Area *) const override { return false; }
    [[nodiscard]] bool IsEmpty() const override { return true; }

    void AddLayout(Layout *, unsigned int = 1,
                           MinorDimensionPosition = MINOR_POSITION_START,
                           MinorDimensionSize = MINOR_SIZE_FULL, float = 100.0f,
                           LayoutPosition = NUX_LAYOUT_END) override
    {
    }

    void AddView(Area *, unsigned int = 1, MinorDimensionPosition = MINOR_POSITION_START,
                         MinorDimensionSize = MINOR_SIZE_FULL, float = 100.0f,
                         LayoutPosition = NUX_LAYOUT_END) override {

    };

    void AddSpace(unsigned int, unsigned int = 0, LayoutPosition = NUX_LAYOUT_END) override {}

    virtual bool CanFocus() { return false; }

    long ComputeContentSize() override { return 0; }
    void ComputeContentPosition(float, float) override {}

    protected:
    Area *Find(long handle);
};
}

#endif
