#pragma once

#include <algorithm>

namespace nux {

struct Size {
    int width = 0;
    int height = 0;

    constexpr Size() = default;
    constexpr Size(int w, int h) : width(w), height(h) {}

    constexpr bool operator==(Size const&) const = default;
};

struct Rect {
    int x = 0;
    int y = 0;
    int width = 0;
    int height = 0;

    constexpr Rect() = default;
    constexpr Rect(int x_, int y_, int width_, int height_)
        : x(x_), y(y_), width(std::max(0, width_)), height(std::max(0, height_)) {}

    constexpr bool operator==(Rect const&) const = default;
};

using Geometry = Rect;

}  // namespace nux
