

#ifndef HLAYOUT_H
#define HLAYOUT_H

#include "LinearLayout.h"

namespace nux
{

class HLayout : public LinearLayout
{
    public:
    HLayout();
    explicit HLayout(std::string name);
    ~HLayout() override;

    long ComputeContentSize() override;
    void ComputeContentPosition(float offsetX, float offsetY) override;
    virtual void HLayoutManagement(int width, int height);
    unsigned int GetMaxStretchFactor() override;

    virtual void GetCompositeList(std::list<Area *> *ViewList);

    void ComputeStacking(int remaining_width, int &offset_space, int &element_margin);

    protected:
    Area *KeyNavIteration(KeyNavDirection direction) override;
};
}

#endif
