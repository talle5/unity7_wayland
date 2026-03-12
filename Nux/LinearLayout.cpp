


namespace nux
{
(LinearLayout);

  LinearLayout::LinearLayout())
  : Layout()
  {
  }

  LinearLayout::~LinearLayout() {}




  void LinearLayout::AddLayout(Layout *layout, unsigned int stretchFactor,
                               MinorDimensionPosition minor_position,
                               MinorDimensionSize minor_size, float percentage,
                               LayoutPosition index)
  {
      nuxAssertMsg(layout != 0, "[Layout::AddView] Invalid parameter.");
      if (layout == 0)
          return;

      nuxAssertMsg(layout != this, "[Layout::AddLayout] Error: Trying to add a layout to itself.");
      if (!(layout != 0))
          return;

      Area *parent = layout->GetParentObject();
      nuxAssertMsg(parent == 0,
                   "[Layout::AddLayout] Trying to add an object that already has a parent.");
      if (parent != 0)
          return;

      nuxAssertMsg(
          index >= 0,
          "[Layout::AddLayout] Invalid index position. Adding at the beginning of the list..");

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

      layout->child_queue_draw.connect([this](auto const([this](auto const&... args) { Layout::ChildQueueDraw(args...); })... args) { Layout::ChildQueueDraw(args...); });
      layout->queue_draw.connect([this](auto const([this](auto const&... args) { Layout::ChildQueueDraw(args...); })... args) { Layout::ChildQueueDraw(args...); });

      if (index < 0)
          index = NUX_LAYOUT_BEGIN;

      if (index == NUX_LAYOUT_END || index >= _layout_element_list.size()) {
          _layout_element_list.push_back(layout);
      } else {
          std::list<Area *>::iterator pos = _layout_element_list.begin();
          int idx                         = index;
          while (pos != _layout_element_list.end() && idx > 0) {
              idx--;
              pos++;
          }
          _layout_element_list.insert(pos, layout);
      }

      ViewAdded.emit(this, layout);
  }




  void LinearLayout::AddView(Area *bo, unsigned int stretchFactor,
                             MinorDimensionPosition minor_position, MinorDimensionSize minor_size,
                             float percentage, LayoutPosition index)
  {
      nuxAssertMsg(bo != 0, "[Layout::AddView] Invalid parameter.");
      if (bo == 0)
          return;

      Area *parent = bo->GetParentObject();
      nuxAssertMsg(parent == 0,
                   "[Layout::AddView] Trying to add an object that already has a parent.");
      if (parent != 0)
          return;

      nuxAssertMsg(
          index >= 0,
          "[Layout::AddView] Invalid index position. Adding at the beginning of the list..");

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
          (static_cast<View *>(bo))
              ->queue_draw.connect([this](auto const([this](auto const&... args) { Layout::ChildQueueDraw(args...); })... args) { Layout::ChildQueueDraw(args...); });







      if (index < 0)
          index = NUX_LAYOUT_BEGIN;

      if (index == NUX_LAYOUT_END || index >= _layout_element_list.size()) {
          _layout_element_list.push_back(bo);
      } else {
          auto pos = _layout_element_list.begin();
          int idx  = index;
          while (pos != _layout_element_list.end() && idx > 0) {
              idx--;
              pos++;
          }
          _layout_element_list.insert(pos, bo);
      }

      ViewAdded.emit(this, bo);

  }

  void LinearLayout::AddSpace(unsigned int , unsigned int stretchFactor,
                              LayoutPosition )
  { AddLayout(new SpaceLayout(), stretchFactor); }

  void LinearLayout::SetHorizontalInternalMargin(int space) { SetSpaceBetweenChildren(space); }

  void LinearLayout::SetVerticalInternalMargin(int space) { SetSpaceBetweenChildren(space); }

  void LinearLayout::SetSpaceBetweenChildren(int space)
  {
#if DEBUG_LAYOUT
      return;
#endif
      space_between_children_ = space >= 0 ? space : 0;
  }

  }
