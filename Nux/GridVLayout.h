

#ifndef GRIDVLAYOUT_H
#define GRIDVLAYOUT_H

#include "Layout.h"

namespace nux {


class GridVLayout : public Layout {






public:
  GridVLayout();
  ~GridVLayout() override;

  long ComputeContentSize() override;

  virtual void GetCompositeList(std::list<Area *> *ViewList);



  void EnablePartialVisibility(bool partial_visibility);



  void SetChildrenSize(int width, int height);



  [[nodiscard]] Size GetChildrenSize() const;



  void ForceChildrenSize(bool force);


  [[nodiscard]] int GetNumColumn() const;


  [[nodiscard]] int GetNumRow() const;



  void SetWidthMatchContent(bool match_content);


  [[nodiscard]] bool GetWidthMatchContent() const;



  void ProcessDraw(GraphicsEngine &graphics_engine, bool force_draw) override;

protected:
  int GetChildPos(Area *child);
  Area *GetChildAtPosition(int pos);
  Area *KeyNavIteration(KeyNavDirection direction) override;

private:
  Size _children_size;
  bool _dynamic_column;
  bool _force_children_size;
  bool _partial_visibility;
  bool _width_match_content;


  int _num_row;
  int _num_column;
};
}

#endif
