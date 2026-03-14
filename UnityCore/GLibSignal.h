
/*
* Copyright (C) 2011-2012 Canonical Ltd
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
* Authored by: Neil Jagdish Patel <neil.patel@canonical.com>
*              Marco Trevisan <marco.trevisan@canonical.com>
*/

#ifndef UNITY_GLIB_SIGNAL_H
#define UNITY_GLIB_SIGNAL_H

#include <functional>
#include <limits>
#include <string>
#include <vector>
#include <memory>
#include <boost/noncopyable.hpp>
#include <glib-object.h>
#include <cstdint>


namespace unity::glib
{

class SignalBase
{
public:
  using Ptr = std::shared_ptr<SignalBase>;

  virtual ~SignalBase();

  bool Disconnect();

  [[nodiscard]] bool Block() const;
  [[nodiscard]] bool Unblock() const;

  [[nodiscard]] GObject* object() const;
  [[nodiscard]] std::string const& name() const;

protected:
  SignalBase();

  GObject* object_;
  guint32 connection_id_;
  std::string name_;
};

template <typename R, typename G, typename... Ts>
class Signal : public SignalBase
{
public:
/* Versions of GCC prior to 4.7 doesn't support the Ts... expansion, we can
 * workaround this issue using the trick below.
 * See GCC bug http://gcc.gnu.org/bugzilla/show_bug.cgi?id=35722 */
#if !defined(__GNUC__) || (__GNUC__ >= 4 && __GNUC_MINOR__ >= 7)
  typedef std::function<R(G, Ts...)> SignalCallback;
#else
  template<template <typename...> class T, typename... params>
  struct expand_variadic {
      using type = T<params...>;
  };

  typedef typename expand_variadic<std::function, R(G, Ts...)>::type SignalCallback;
#endif

  inline Signal() {}
  inline Signal(G object, std::string const& signal_name, SignalCallback const&);

  inline bool Connect(G Object, std::string const& signal_name, SignalCallback const&);

private:
  static R Callback(G Object, Ts... vs, Signal* self);

  SignalCallback callback_;
};

class SignalManager
{
public:
  SignalManager();
  ~SignalManager();
  SignalBase::Ptr Add(SignalBase* signal);
  SignalBase::Ptr Add(SignalBase::Ptr const& signal);
  template <typename R, typename G, typename... Ts>
  SignalBase::Ptr Add(G object, std::string const& signal_name, typename Signal<R, G, Ts...>::SignalCallback const&);

  bool Block(void* object = (void*) std::numeric_limits<uintptr_t>::max(), std::string const& signal_name = "");
  bool Unblock(void* object = (void*) std::numeric_limits<uintptr_t>::max(), std::string const& signal_name = "");

  bool Disconnect(void* object, std::string const& signal_name = "");

private:
  bool ForeachMatchedSignal(void* object, std::string const& signal_name, std::function<void(SignalBase::Ptr const&)> action, bool erase_after = false);
  static void OnObjectDestroyed(SignalManager* self, GObject* old_obj);

protected:
  std::vector<SignalBase::Ptr> connections_;
};

}


#include "GLibSignal-inl.h"

#endif
