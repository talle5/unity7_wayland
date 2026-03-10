

#ifndef NUX_CORE_PROPERTY_ANIMATION_H
#define NUX_CORE_PROPERTY_ANIMATION_H

#include <memory>
#include "Animation.h"
#include "Property.h"

namespace nux
{
namespace animation
{

template <typename T>
std::shared_ptr<AnimateValue<T>> animate_property(Property<T>& prop,
                                                    T const& start,
                                                    T const& finish,
                                                    int ms_duration)
{
  auto anim = std::make_shared<AnimateValue<T>>(start, finish, ms_duration);
  anim->updated.connect([&prop](T const& v) { prop = v; });
  return anim;
}

}}

#endif
