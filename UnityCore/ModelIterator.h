
/*
 * Copyright (C) 2012 Canonical Ltd
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License version 3 as
 * published by the Free Software Foundation.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program.  If not, see <http://www.gnu.org/licenses/>.
 *
 * Authored by: Gordon Allott <gord.allott@canonical.com>
 */
#ifndef UNITY_MODEL_ITERATOR_H
#define UNITY_MODEL_ITERATOR_H

#include <dee.h>
#include <iterator>
#include "GLibWrapper.h"


namespace unity::dash
{

// Provides an iterator that will iterate a DeeModel from a Results object
// based on the category you give it

template<class Adaptor>
class ModelIterator : public std::iterator<std::random_access_iterator_tag, Adaptor>
{
public:
  ModelIterator(glib::Object<DeeModel> model);
  ModelIterator(glib::Object<DeeModel> model, DeeModelIter* iter_, DeeModelTag* tag);
  ModelIterator(ModelIterator const& copy) : model_(copy.model_), iter_(copy.iter_), tag_(copy.tag_), iter_result_(copy.iter_result_){};

  ModelIterator& operator=(ModelIterator const& rhs);

  //Iterator methods
  ModelIterator& operator++();
  ModelIterator  operator++(int);
  ModelIterator& operator+=(int value);
  ModelIterator  operator+(int value) const;

  ModelIterator& operator--();
  ModelIterator  operator--(int);
  ModelIterator& operator-=(int value);
  ModelIterator  operator-(int value) const;

  ModelIterator operator[](int value);
  friend inline bool operator<(const ModelIterator& lhs, const ModelIterator& rhs)
  {
    return (dee_model_get_position(lhs.model_, lhs.iter_) < dee_model_get_position(rhs.model_, rhs.iter_));
  }

  friend inline bool operator>(const ModelIterator& lhs, const ModelIterator& rhs)
  {
    return (dee_model_get_position(lhs.model_, lhs.iter_) > dee_model_get_position(rhs.model_, rhs.iter_));
  }

  friend inline bool operator<=(const ModelIterator& lhs, const ModelIterator& rhs)
  {
    return (dee_model_get_position(lhs.model_, lhs.iter_) <= dee_model_get_position(rhs.model_, rhs.iter_));
  }

  friend inline bool operator>=(const ModelIterator& lhs, const ModelIterator& rhs)
  {
    return (dee_model_get_position(lhs.model_, lhs.iter_) >= dee_model_get_position(rhs.model_, rhs.iter_));
  }
  
  friend inline bool operator==(const ModelIterator& lhs, const ModelIterator& rhs)
  {
    return (lhs.iter_ == rhs.iter_);
  }

  friend inline bool operator!=(const ModelIterator& lhs, const ModelIterator& rhs)
  {
    return !(lhs == rhs);
  }
  Adaptor& operator*();

  /* convenience methods */
  bool IsLast();
  bool IsFirst();

private:
  glib::Object<DeeModel> model_;
  DeeModelIter* iter_;
  DeeModelTag* tag_;
  Adaptor iter_result_;  
};

template<class Adaptor>
ModelIterator<Adaptor>::ModelIterator(glib::Object<DeeModel> model)
  : model_(model)
  , iter_(model ? dee_model_get_first_iter(model) : NULL)
  , tag_(NULL)
  , iter_result_(model_, iter_, tag_)
{
}

template<class Adaptor>
ModelIterator<Adaptor>::ModelIterator(glib::Object<DeeModel> model, DeeModelIter* iter, DeeModelTag* tag)
  : model_(model)
  , iter_(iter)
  , tag_(tag)
  , iter_result_(model_, iter_, tag_)
{
}

template<class Adaptor>
ModelIterator<Adaptor> ModelIterator<Adaptor>::operator[](int value)
{
  return ModelIterator<Adaptor>(model_, dee_model_get_iter_at_row(model_, value), tag_);
}

template<class Adaptor>
ModelIterator<Adaptor>& ModelIterator<Adaptor>::operator=(ModelIterator const& rhs)
{
  model_ = rhs.model_;
  iter_ = rhs.iter_;
  tag_ = rhs.tag_;
  iter_result_.SetTarget(model_, iter_, tag_);

  return *this;
}

template<class Adaptor>
ModelIterator<Adaptor>& ModelIterator<Adaptor>::operator++()
{
  iter_ = dee_model_next(model_, iter_);
  return *this;
}

template<class Adaptor>
ModelIterator<Adaptor>& ModelIterator<Adaptor>::operator+=(int count)
{
  if (dee_model_is_last(model_, iter_))
    return *this;

  for (int index = 0; index < count; index++)
    iter_ = dee_model_next(model_, iter_);
  
  return *this;
}

template<class Adaptor>
ModelIterator<Adaptor> ModelIterator<Adaptor>::operator++(int)
{
  ModelIterator tmp(*this);
  operator++();
  return tmp;
}

template<class Adaptor>
ModelIterator<Adaptor> ModelIterator<Adaptor>::operator+(int count) const
{
  ModelIterator tmp(*this);
  tmp += count;
  return tmp;
}

template<class Adaptor>
ModelIterator<Adaptor>& ModelIterator<Adaptor>::operator--()
{
  iter_ = dee_model_prev(model_, iter_);
  return *this;
}

template<class Adaptor>
ModelIterator<Adaptor>& ModelIterator<Adaptor>::operator-=(int count)
{
  if (dee_model_is_first(model_, iter_))
    return *this;

  for (int index = 0; index < count; index++)
    iter_ = dee_model_prev(model_, iter_);

  return *this;
}

template<class Adaptor>
ModelIterator<Adaptor> ModelIterator<Adaptor>::operator--(int)
{
  ModelIterator<Adaptor> tmp(*this);
  operator--();
  return tmp;
}

template<class Adaptor>
ModelIterator<Adaptor> ModelIterator<Adaptor>::operator-(int count) const
{
  ModelIterator<Adaptor> tmp(*this);
  tmp -= count;
  return tmp;
}

template<class Adaptor>
Adaptor& ModelIterator<Adaptor>::operator*()
{
  iter_result_.SetTarget(model_, iter_, tag_);
  return iter_result_;
}

template<class Adaptor>
bool ModelIterator<Adaptor>::IsLast()
{
  if (!model_) return true;
  return (dee_model_is_last(model_, iter_));
}

template<class Adaptor>
bool ModelIterator<Adaptor>::IsFirst()
{
  if (!model_) return true;
  return (dee_model_is_first(model_, iter_));
}

}


#endif 
