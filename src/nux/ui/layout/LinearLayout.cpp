

#include "LinearLayout.h"

#include "View.h"

namespace nux {

LinearLayout::LinearLayout() : Layout() {}

LinearLayout::~LinearLayout() {}

void LinearLayout::AddLayout(Layout* layout, unsigned int stretchFactor,
                             MinorDimensionPosition minor_position, MinorDimensionSize minor_size,
                             float percentage, LayoutPosition index) {
    if (layout == 0)
        return;

    Area* parent = layout->GetParentObject();
    if (parent != 0)
        return;
    layout->SetScaleFactor(stretchFactor);
    layout->SetPositioning(minor_position);
    layout->SetExtend(minor_size);

    if (percentage < 1.0f) {
        layout->SetPercentage(1.0f);
    } else if (percentage > 100.0f) {
        layout->SetPercentage(100.0f);
    } else {
        layout->SetPercentage(percentage);
    }

    layout->SetParentObject(this);

    layout->child_queue_draw.connect(nux::MemFun(this, &Layout::ChildQueueDraw));
    layout->queue_draw.connect(nux::MemFun(this, &Layout::ChildQueueDraw));

    if (index < 0)
        index = NUX_LAYOUT_BEGIN;

    if (index == NUX_LAYOUT_END || index >= _layout_element_list.size()) {
        _layout_element_list.push_back(layout);
    } else {
        std::list<Area*>::iterator pos = _layout_element_list.begin();
        int idx = index;
        while (pos != _layout_element_list.end() && idx > 0) {
            idx--;
            pos++;
        }
        _layout_element_list.insert(pos, layout);
    }

    ViewAdded.emit(this, layout);
}

void LinearLayout::AddView(Area* bo, unsigned int stretchFactor,
                           MinorDimensionPosition minor_position, MinorDimensionSize minor_size,
                           float percentage, LayoutPosition index) {
    if (bo == 0)
        return;

    Area* parent = bo->GetParentObject();
    if (parent != 0)
        return;

    bo->SetScaleFactor(stretchFactor);
    bo->SetPositioning(minor_position);
    bo->SetExtend(minor_size);

    if (percentage < 1.0f) {
        bo->SetPercentage(1.0f);
    } else if (percentage > 100.0f) {
        bo->SetPercentage(100.0f);
    } else {
        bo->SetPercentage(percentage);
    }

    bo->SetParentObject(this);

    if (bo->IsView())
        (static_cast<View*>(bo))->queue_draw.connect(nux::MemFun(this, &Layout::ChildQueueDraw));

    if (index < 0)
        index = NUX_LAYOUT_BEGIN;

    if (index == NUX_LAYOUT_END || index >= _layout_element_list.size()) {
        _layout_element_list.push_back(bo);
    } else {
        auto pos = _layout_element_list.begin();
        int idx = index;
        while (pos != _layout_element_list.end() && idx > 0) {
            idx--;
            pos++;
        }
        _layout_element_list.insert(pos, bo);
    }

    ViewAdded.emit(this, bo);
}

void LinearLayout::AddSpace(unsigned int, unsigned int stretchFactor, LayoutPosition) {
    AddLayout(new SpaceLayout(), stretchFactor);
}

void LinearLayout::SetHorizontalInternalMargin(int space) {
    SetSpaceBetweenChildren(space);
}

void LinearLayout::SetVerticalInternalMargin(int space) {
    SetSpaceBetweenChildren(space);
}

void LinearLayout::SetSpaceBetweenChildren(int space) {
#if DEBUG_LAYOUT
    return;
#endif
    space_between_children_ = space >= 0 ? space : 0;
}

}  // namespace nux
