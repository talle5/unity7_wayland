

#ifndef NUX_KINETIC_SCROLLING_ENUMS_H
#define NUX_KINETIC_SCROLLING_ENUMS_H
namespace nux
{

enum BoundsBehavior
{
  StopAtBounds,
  DragOverBounds,
  DragAndOvershootBounds
};

enum ScrollableDirections
{
  ScrollableDirectionsAuto,
  ScrollableDirectionsHorizontal,
  ScrollableDirectionsVertical,
  ScrollableDirectionsHorizontalAndVertical
};


enum KineticScrollerAxisState
{


  KineticScrollerAxisStateIdle,


  KineticScrollerAxisStatePressed,


  KineticScrollerAxisStateFollowingFinger,


  KineticScrollerAxisStateMovingByInertia };

}
#endif
