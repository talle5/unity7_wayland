

#ifndef VLAYOUT_H
#define VLAYOUT_H

#include "LinearLayout.h"

namespace nux
{

class VLayout : public LinearLayout
{
    public:
    VLayout();
    VLayout(std::string name, );
    ~VLayout() override;

    long ComputeContentSize() override;
    void ComputeContentPosition(float offsetX, float offsetY) override;
    virtual void VLayoutManagement(int width, int height);
    unsigned int GetMaxStretchFactor() override;

    virtual void GetCompositeList(std::list<Area *> *ViewList);

    void ComputeStacking(int length, int &offset_space, int &element_margin);

    protected:
    Area *KeyNavIteration(KeyNavDirection direction) override;
};
}

#endif
