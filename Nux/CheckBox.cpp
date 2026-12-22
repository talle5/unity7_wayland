

#include "CheckBox.h"
#include "AbstractCheckedButton.h"
#include "AbstractPaintLayer.h"
#include "/home/talles/Documentos/code/c++/nux/NuxCore/color/Color.h"
#include "GraphicsEngine.h"

#include "Painter.h"
#include "Rect.h"
#include <string>

namespace nux
{
(CheckBox);

CheckBox::CheckBox(const std::string &str, bool state) : AbstractCheckedButton(str, state) {}

CheckBox::~CheckBox() = default;

void CheckBox::Draw(GraphicsEngine &graphics_engine, bool )
{
    Geometry base = GetGeometry();
    graphics_engine.PushClippingRectangle(base);

    InteractState is;
    is.is_on = active_;

    if (visual_state_ == VISUAL_STATE_PRESSED) {
        is.is_focus = true;
    } else if (visual_state_ == VISUAL_STATE_PRELIGHT) {
        is.is_prelight = true;
    } else {
        is.is_focus    = false;
        is.is_prelight = false;
    }

    GetPainter().PushPaintLayerStack();
    {
        GetPainter().PaintCheckBox(graphics_engine, check_area_->GetGeometry(), is,
                                   RGB(0xff000000));
        static_text_->ProcessDraw(graphics_engine, true);
    }
    GetPainter().PopPaintLayerStack();

    graphics_engine.PopClippingRectangle();
}

void CheckBox::RecvClick(int , int , unsigned long ,
                         unsigned long )
{
    active_ = !active_;

    click.emit(this);
    state_change.emit(this);
}

void CheckBox::Activate()
{
    if (active_ == true) {

        return;
    }

    active_ = true;
    state_change.emit(this);
}

void CheckBox::Deactivate()
{
    if (active_ == false)
        return;

    if (active_ == false) {

        return;
    }

    active_ = false;
    state_change.emit(this);
}
}
