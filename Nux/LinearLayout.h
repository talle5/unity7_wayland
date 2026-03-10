

#ifndef LINEARLAYOUT_H
#define LINEARLAYOUT_H

#include "Layout.h"

namespace nux
{


class LinearLayout : public Layout
{
    public:
    void AddLayout(Layout *, unsigned int stretchFactor = 1,
                           MinorDimensionPosition    = MINOR_POSITION_START,
                           MinorDimensionSize extend = MINOR_SIZE_FULL, float percentage = 100.0f,
                           LayoutPosition = NUX_LAYOUT_END) override;



    void AddView(Area *baseobject, unsigned int stretchFactor = 1,
                         MinorDimensionPosition positioning = MINOR_POSITION_START,
                         MinorDimensionSize extend = MINOR_SIZE_FULL, float percentage = 100.0f,
                         LayoutPosition index = NUX_LAYOUT_END) override;
    void AddSpace(unsigned int width, unsigned int stretchFactor = 0,
                          LayoutPosition index = NUX_LAYOUT_END) override;


    void SetHorizontalInternalMargin(int space);

    void SetVerticalInternalMargin(int space);



    void SetSpaceBetweenChildren(int space);

    protected:
    LinearLayout();
    ~LinearLayout() override;
};
}

#endif
