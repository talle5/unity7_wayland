
/*
 * Copyright (C) 2013 Canonical Ltd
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
 * Authored by: Marco Trevisan <marco.trevisan@canonical.com>
 */

#ifndef UNITY_ACTION_HANDLE_H
#define UNITY_ACTION_HANDLE_H
#include <functional>

namespace unity::action
{
struct handle {
    constexpr handle() : handle_(0) {}
    constexpr handle(unsigned long val) : handle_(val) {}
    constexpr operator unsigned long() const { return handle_; }
    inline handle &operator++()
    {
        ++handle_;
        return *this;
    }
    inline handle operator++(int)
    {
        auto tmp = *this;
        ++handle_;
        return tmp;
    }
    inline handle &operator--()
    {
        --handle_;
        return *this;
    }
    inline handle operator--(int)
    {
        auto tmp = *this;
        --handle_;
        return tmp;
    }

    private:
    unsigned long handle_;
};
} // action namespace
  // unity namespace

namespace std
{
// Template specialization, needed for unordered_{map,set}
template <> struct hash<unity::action::handle> {
    std::size_t operator()(unity::action::handle const &h) const
    { return std::hash<unsigned long>()(h); }
};
}

#endif // UNITY_ACTION_HANDLE_H
