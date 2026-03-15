

#ifndef RECT_H
#define RECT_H

#include "../NuxCore/Math/Point.h"
#include <ostream>
#include <utility>

namespace nux
{

class Rect
{
    public:
    Rect() : x(0), y(0), width(0), height(0) {}

    Rect(int x_, int y_, int width_, int height_)
        : x(x_), y(y_), width(std::max<int>(0, width_)), height(std::max<int>(0, height_))
    {
    }

    Rect(const Rect &r) = default;

    Rect(Rect &&r) : Rect() { swap(*this, r); }

    Rect &operator=(Rect r)
    {
        swap(*this, r);
        return *this;
    }

    bool operator==(const Rect &r) const
    { return (x == r.x) && (y == r.y) && (width == r.width) && (height == r.height); }

    bool operator!=(const Rect &r) const { return !(*this == r); }

    [[nodiscard]] bool Isnullptr() const { return ((width == 0) || (height == 0)); }

    void Set(int px, int py, int w, int h)
    {
        x      = px;
        y      = py;
        width  = w;
        height = h;
    }

    void SetPosition(int px, int py)
    {
        x = px;
        y = py;
    }

    void SetSize(int w, int h)
    {
        width  = w;
        height = h;
    }

    [[nodiscard]] bool IsInside(const Point2D<float> &p) const
    { return ((x <= p.x) && (x + width > p.x) && (y <= p.y) && (y + height > p.y)); }

    [[nodiscard]] bool IsPointInside(int x_, int y_) const
    { return ((x <= x_) && (x + width > x_) && (y <= y_) && (y + height > y_)); }

    [[nodiscard]] bool IsIntersecting(const Rect &r) const
    {
        return !((r.x > x + width) || (r.x + r.width < x) || (r.y > y + height)
                 || (r.y + r.height < y));
    }

    [[nodiscard]] Rect Intersect(const Rect &r) const
    {

        if (IsIntersecting(r)) {
            const Point2D<float> &ul1 = Point2D<float>(x, y);
            const Point2D<float> &ul2 = Point2D<float>(r.x, r.y);
            int xx                    = std::max<int>(ul1.x, ul2.x);
            int yy                    = std::max<int>(ul1.y, ul2.y);
            int ww                    = std::min<int>(ul1.x + width, ul2.x + r.width) - xx;
            int hh                    = std::min<int>(ul1.y + height, ul2.y + r.height) - yy;

            return {xx, yy, ww, hh};
        }

        return {};
    }

    void Expand(int dx, int dy)
    {
        if (!Isnullptr()) {
            x      -= dx;
            y      -= dy;
            width  += 2 * dx;
            height += 2 * dy;
        }
    }

    [[nodiscard]] Rect GetExpand(int dx, int dy) const
    {
        Rect r = Rect(x - dx, y - dy, width + 2 * dx, height + 2 * dy);

        if (r.Isnullptr()) {
            return {0, 0, 0, 0};
        }

        return r;
    }

    Rect operator+(Rect const &rhs)
    {
        return {this->x + rhs.x, this->y + rhs.y, this->width + rhs.width,
                this->height + rhs.height};
    }

    Rect operator-(Rect const &rhs)
    {
        return {this->x - rhs.x, this->y - rhs.y, this->width - rhs.width,
                this->height - rhs.height};
    }

    Rect operator*(float scalar) const
    {
        return {static_cast<int>(this->x * scalar), static_cast<int>(this->y * scalar), static_cast<int>(this->width * scalar),
                    static_cast<int>(this->height * scalar)};
    }

    std::ostream &operator<<(std::ostream &os)
    {
        return os << "Rect, x: " << this->x << " y: " << this->y << " width: " << this->width
                  << " height: " << this->height;
    }

    [[nodiscard]] int GetWidth() const { return width; }
    [[nodiscard]] int GetHeight() const { return height; }

    [[nodiscard]] Point2D<float> GetCenter() const { return Point2D<float>(x + width / 2, y + height / 2); }

    [[nodiscard]] Point2D<float> GetPosition() const { return Point2D<float>(x, y); }

    void SetWidth(int w) { width = w; }
    void SetHeight(int h) { height = h; }
    void SetX(int px) { x = px; }
    void SetY(int py) { y = py; }

    void OffsetSize(int dw, int dh)
    {
        width  += dw;
        height += dh;

        if (width < 0)
            width = 0;

        if (height < 0)
            height = 0;
    }

    void OffsetPosition(int dx, int dy)
    {
        x += dx;
        y += dy;
    }

    friend void swap(Rect &lhs, Rect &rhs)
    {
        using std::swap;
        swap(lhs.x, rhs.x);
        swap(lhs.y, rhs.y);
        swap(lhs.width, rhs.width);
        swap(lhs.height, rhs.height);
    }

    int x, y;
    int width, height;
};

using Geometry = Rect;
}

#endif
