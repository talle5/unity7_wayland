


#ifndef UTILS_H
#define UTILS_H


#ifndef IN_BOUNDS
#define IN_BOUNDS( x, lo, hi ) ((x) >= (lo) && (x) <= (hi))
#endif


#ifndef PT_IN_BOX
#define PT_IN_BOX( x, y, lo_x, hi_x, lo_y, hi_y ) ( IN_BOUNDS(x,lo_x,hi_x) && IN_BOUNDS(y,lo_y,hi_y))
#endif

namespace nux
{
  using EventCycleStatus = enum
  {
    eSolveNone                      = (0L),
    eMouseEventSolved               = (1L),
    eKeyEventSolved                 = (1L) << 1,
    eDoNotProcess                   = (1L) << 2,
    EVENT_CYCLE_EXCLUSIVE           = (1L) << 3,
    EVENT_CYCLE_EXCLUSIVE_CONTINUE  = (1L) << 4,
    EVENT_CYCLE_SOLVED              = (1L) << 5,
    EVENT_CYCLE_DO_NOT_PROCESS      = (1L) << 6,
    EVENT_CYCLE_RESET_AREA_STATE    = (1L) << 7,
  };

  enum PositionPolicy
  {
    ePositionLeft,
    ePositionRight,
    ePositionCenter,
    ePositionFull,
    ePositionProportional,
  };

  enum SizePolicy
  {
    eSizeFixed,
    eSizeResizeable,
  };

  using ShapeCornerType = enum
  {
    eCornerNone         = 0,
    eCornerTopLeft      = (1L),
    eCornerTopRight     = (1L << 1),
    eCornerBottomLeft   = (1L << 2),
    eCornerBottomRight  = (1L << 3),
    eAllCorners         = eCornerTopLeft | eCornerTopRight | eCornerBottomLeft | eCornerBottomRight,
  };

  enum TextureAlignment
  {
    eTACenter,
    eTALeft,
    eTARight,
    eTATop,
    eTABottom
  };

  enum VerticalAlignment
  {
    eVACenter,
    eVATop,
    eVABottom
  };

  enum HorizontalAlignment
  {
    eHACenter,
    eHALeft,
    eHARight,
  };

  using DrawAreaContext = struct
  {
    int x;
    int y;
    int width;
    int height;

    int x_clipregion;
    int y_clipregion;
    int width_clipregion;
    int height_clipregion;

  };


  bool IsMouseOwned();

}

#endif
