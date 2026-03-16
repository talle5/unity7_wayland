

#ifndef GRIDHLAYOUT_H
#define GRIDHLAYOUT_H

#include "Layout.h"

namespace nux
{

class GridHLayout : public Layout
{

    public:
    enum FillingOrder { FILL_HORIZONTAL, FILL_VERTICAL };

    GridHLayout();
    ~GridHLayout() override;

    virtual void GetCompositeList(std::list<Area *> *ViewList);

    void EnablePartialVisibility(bool partial_visibility);

    void SetChildrenSize(int width, int height);

    [[nodiscard]] Size GetChildrenSize() const;

    void ForceChildrenSize(bool force);

    [[nodiscard]] int GetNumColumn() const;

    [[nodiscard]] int GetNumRow() const;

    void MatchContentSize(bool match_content);

    [[nodiscard]] bool IsMatchingContentSize() const;

    void ProcessDraw(GraphicsEngine &graphics_engine, bool force_draw) override;

    void SetSpaceBetweenChildren(int horizontal_space, int vertical_space);

    void SetFillingOrder(FillingOrder order);
    [[nodiscard]] FillingOrder GetFillingOrder() const;

    protected:
    long ComputeLayoutRowOrder();
    long ComputeLayoutColumnOrder();

    long ComputeContentSize() override;

    int GetChildPos(Area *child);
    Area *GetChildAtPosition(int pos);

    Area *KeyNavIterationRowOrder(KeyNavDirection direction);
    Area *KeyNavIterationColumnOrder(KeyNavDirection direction);
    Area *KeyNavIteration(KeyNavDirection direction) override;

    FillingOrder filling_order_;
    int m_v_in_margin;
    int m_h_in_margin;

    private:
    Size _children_size;
    bool _dynamic_column;
    bool _force_children_size;
    bool _partial_visibility;
    bool match_content_size_;

    int _num_row;
    int _num_column;
};
}

#endif
