

#ifndef LINE2D_H
#define LINE2D_H

#include "Vector.h"
#include <cmath>

namespace nux
{

template <typename T> class Line2D
{
    public:
    Line2D();
    ~Line2D();
    Line2D(const Line2D &line);
    Line2D(T lx_start, T ly_start, T lz_start, T lx_end, T ly_end, T lz_end);
    Line2D(const Vec2<T> &pt, Vec2<T> v);

    const Line2D<T> &operator=(const Line2D<T> &);
    bool operator==(const Line2D<T> &line) const;

    [[nodiscard]] float Length() const;
    const Vec2<T> GetDirectionVector() const;
    const Vec2<T> GetStartPoint() const;
    const Vec2<T> GetEndPoint() const;

    private:
    T x_start, y_start;
    T x_end, y_end;
};

template <typename T> Line2D<T>::Line2D() { x_start = y_start = x_end = y_end = 0; }

template <typename T> Line2D<T>::~Line2D() = default;

template <typename T> Line2D<T>::Line2D(const Line2D &line)
{
    x_start = line.x_start;
    x_end   = line.x_end;
    y_start = line.y_start;
    y_end   = line.y_end;
}

template <typename T>
Line2D<T>::Line2D(T lx_start, T ly_start, T lz_start, T lx_end, T ly_end, T lz_end)
{
    x_start = lx_start;
    x_end   = lx_end;
    y_start = ly_start;
    y_end   = ly_end;
}

template <typename T> Line2D<T>::Line2D(const Vec2<T> &pt, Vec2<T> v)
{
    x_start = pt.x;
    y_start = pt.y;

    x_end = x_start + v.x;
    y_end = y_start + v.y;
}

template <typename T> const Line2D<T> &Line2D<T>::operator=(const Line2D<T> &Line)
{
    x_start = Line.x_start;
    x_end   = Line.x_end;
    y_start = Line.y_start;
    y_end   = Line.y_end;
}

template <typename T> bool Line2D<T>::operator==(const Line2D<T> &line) const
{
    if ((x_start == line.x_start) && (y_start == line.y_start) && (x_end == line.x_end)
        && (y_end == line.y_end)) {
        return true;
    } else {
        return false;
    }
}

template <typename T> float Line2D<T>::Length() const
{
    float l;
    l = (float)std::sqrt((x_end - x_start) * (x_end - x_start)
                         + (y_end - y_start) * (y_end - y_start));

    return l;
}

template <typename T> const Vec2<T> Line2D<T>::GetDirectionVector() const
{ return Vec2<T>(x_start - x_end, y_start - y_end); }

template <typename T> const Vec2<T> Line2D<T>::GetStartPoint() const
{
    Vec2<T> p(x_start, y_start);
    return p;
}

template <typename T> const Vec2<T> Line2D<T>::GetEndPoint() const
{
    Vec2<T> p(x_end, y_end);
    return p;
}



template <typename T> class Line3D
{
    public:
    Line3D();
    ~Line3D();
    Line3D(const Line3D &line);
    Line3D(T lx_start, T ly_start, T lz_start, T lx_end, T ly_end, T lz_end);
    Line3D(const Vec3<T> &pt, Vec3<T> v);

    const Line3D<T> &operator=(const Line3D<T> &);
    bool operator==(const Line3D<T> &line) const;

    [[nodiscard]] float Length() const;
    const Vec3<T> GetDirectionVector() const;
    const Vec3<T> GetStartPoint() const;
    const Vec3<T> GetEndPoint() const;

    private:
    T x_start, y_start, z_start;
    T x_end, y_end, z_end;
};

template <typename T> Line3D<T>::Line3D()
{ x_start = y_start = z_start = x_end = y_end = z_end = 0; }

template <typename T> Line3D<T>::~Line3D() = default;

template <typename T> Line3D<T>::Line3D(const Line3D &line)
{
    x_start = line.x_start;
    x_end   = line.x_end;
    y_start = line.y_start;
    y_end   = line.y_end;
    z_start = line.z_start;
    z_end   = line.z_end;
}

template <typename T>
Line3D<T>::Line3D(T lx_start, T ly_start, T lz_start, T lx_end, T ly_end, T lz_end)
{
    x_start = lx_start;
    x_end   = lx_end;
    y_start = ly_start;
    y_end   = ly_end;
    z_start = lz_start;
    z_end   = lz_end;
}

template <typename T> Line3D<T>::Line3D(const Vec3<T>&pt, Vec3<T> v)
{
    x_start = pt.x;
    y_start = pt.y;
    z_start = pt.z;

    x_end = x_start + v.x;
    y_end = y_start + v.y;
    z_end = y_start + v.z;
}

template <typename T> const Line3D<T> &Line3D<T>::operator=(const Line3D<T> &Line)
{
    x_start = Line.x_start;
    y_start = Line.y_start;
    z_start = Line.z_start;
    x_end   = Line.x_end;
    y_end   = Line.y_end;
    z_end   = Line.z_end;
}

template <typename T> bool Line3D<T>::operator==(const Line3D &line) const
{
    if ((x_start == line.x_start) && (y_start == line.y_start) && (z_start == line.z_start)
        && (x_end == line.x_end) && (y_end == line.y_end) && (z_end == line.z_end)) {
        return true;
    } else {
        return false;
    }
}

template <typename T> float Line3D<T>::Length() const
{
    float l;
    l = (float)std::sqrt((x_end - x_start) * (x_end - x_start)
                         + (y_end - y_start) * (y_end - y_start)
                         + (z_end - z_start) * (z_end - z_start));

    return l;
}

template <typename T> const Vec3<T> Line3D<T>::GetDirectionVector() const
{ return Vec3<T>(x_start - x_end, y_start - y_end, z_start - z_end); }

template <typename T> const Vec3<T> Line3D<T>::GetStartPoint() const
{
    Vec3<T> p(x_start, y_start, z_start);
    return p;
}

template <typename T> const Vec3<T> Line3D<T>::GetEndPoint() const
{
    Vec3<T> p(x_end, y_end, z_end);
    return p;
}


};

#endif
