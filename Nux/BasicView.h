

#ifndef BASIC_VIEW_H
#define BASIC_VIEW_H

#include "../NuxGraphics/GraphicsEngine.h"
#include "View.h"
namespace nux
{

class BasicView : public nux::View
{
    public:
    BasicView();
    ~BasicView() override;

    protected:
    void Draw(nux::GraphicsEngine &graphics_engine, bool force_draw) override;
};

}
#endif
