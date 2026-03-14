#ifndef VECTOR2_H
#define VECTOR2_H

#include "../Exception.h"

namespace nux
{
class Matrix2;

template <typename T> class Vec2
{
    public:
    Vec2(const T &fx, const T &fy)
    {
        x = fx;
        y = fy;
    }

    Vec2(const Vec2<T> &v)
    {
        x = v.x;
        y = v.y;
    }

    Vec2 &operator=(const Vec2 &v)
    = default;

    bool operator==(const Vec2<T> &v) const
    {
        if ((x == v.x) && (y == v.y)) {
            return true;
        }

        return false;
    }

    bool operator!=(const Vec2<T> &v) const { return !(*this == v); }

    Vec2<T> operator+(const Vec2<T> &v) const { return Vec2<T>(x + v.x, y + v.y); }

    Vec2<T> operator*(const Vec2<T> &v) const { return Vec2<T>(x * v.x, y * v.y); }

    Vec2<T> operator-(const Vec2<T> &v) const { return Vec2<T>(x - v.x, y - v.y); }

    Vec2<T> operator-() const { return Vec2<T>(-x, -y); }

    Vec2 &operator*=(const Vec2<T> &v)
    {
        x *= v.x;
        y *= v.y;
        return *this;
    }

    Vec2 &operator+=(const Vec2<T> &v)
    {
        x += v.x;
        y += v.y;
        return *this;
    }

    Vec2 &operator-=(const Vec2<T> &v)
    {
        x -= v.x;
        y -= v.y;
        return *this;
    }

    Vec2<T> operator/(const T &f) const
    {
        if (f == 0) {
            throw DivisionByZeroException();
        }

        return Vec2(x / f, y / f);
    }

    Vec2<T> operator*(const T &f) const { return Vec2<T>(x * f, y * f); }

    T &operator[](int i) { return *(&x + i); }

    const T &operator[](int i) const { return *(&x + i); }

    T Length() const { return (T)sqrt(x * x + y * y); }

    T DotProduct(const Vec2<T> &v) const { return x * v.x + y * v.y; }

    T CrossProduct(const Vec2<T> &v) const
    {
        T val;
        val = x * v.y - y * v.x;
        return val;
    }

    void Normalize()
    {
        T l = Length();

        if (l == 0) {
            throw DivisionByZeroException();
        }

        x = x / l;
        y = y / l;
    }

    T DotProduct(const Vec2<T> &lhs, const Vec2<T> &rhs) { return lhs.x * rhs.x + lhs.y * rhs.y; }

    T CrossProduct(const Vec2<T> &lhs, const Vec2<T> &rhs)
    { return lhs.x * rhs.y - lhs.y * rhs.x; }

    friend class Matrix2;

    T x, y;
};

template <typename T> class Vec3
{
    public:
    Vec3()
    {
        x = 0;
        y = 0;
        z = 0;
    }

    ~Vec3() {}

    Vec3(const T &fx, const T &fy, const T &fz)
    {
        x = fx;
        y = fy;
        z = fz;
    }

    Vec3(const Vec3<T> &v)
    {
        x = v.x;
        y = v.y;
        z = v.z;
    }

    Vec3<float> &operator=(const Vec3<T> &v)
    = default;

    bool operator==(const Vec3<T> &v) const
    {
        if ((x == v.x) && (y == v.y) && (z == v.z)) {
            return true;
        }

        return false;
    }

    bool operator!=(const Vec3<T> &v) const { return !(*this == v); }

    Vec3<T> operator+(const Vec3<T> &v) const { return Vec3<T>(x + v.x, y + v.y, z + v.z); }

    Vec3<T> operator*(const Vec3<float> &v) const { return Vec3<T>(x * v.x, y * v.y, z * v.z); }

    Vec3<T> operator-(const Vec3<float> &v) const { return Vec3<T>(x - v.x, y - v.y, z - v.z); }

    Vec3<T> operator-() const { return Vec3(-x, -y, -z); }

    Vec3<float> &operator*=(const Vec3<float> &v)
    {
        x *= v.x;
        y *= v.y;
        z *= v.z;
        return *this;
    }

    Vec3<float> &operator+=(const Vec3<float> &v)
    {
        x += v.x;
        y += v.y;
        z += v.z;
        return *this;
    }

    Vec3<float> &operator-=(const Vec3<float> &v)
    {
        x -= v.x;
        y -= v.y;
        z -= v.z;
        return *this;
    }

    Vec3<T> operator/(const T &f) const
    {
        if (f == 0) {
            throw DivisionByZeroException();
        }

        return Vec3<T>(x / f, y / f, z / f);
    }

    Vec3<T> operator*(const T &f) const { return Vec3<T>(x * f, y * f, z * f); }

    Vec3<float> &operator/=(const T &f)
    {
        if (f == 0) {
            throw DivisionByZeroException();
        }

        x = x / f;
        y = y / f;
        z = z / f;
        return *this;
    }

    Vec3<float> &operator*=(const T &f)
    {
        x = x * f;
        y = y * f;
        z = z * f;
        return *this;
    }

    T &operator[](int i) { return *(&x + i); }

    const T &operator[](int i) const { return *(&x + i); }

    [[nodiscard]] T Length() const { return sqrt(x * x + y * y + z * z); }

    [[nodiscard]] T LengthSquared() const { return (x * x + y * y + z * z); }

    [[nodiscard]] T DotProduct(const Vec3<T> &v) const { return x * v.x + y * v.y + z * v.z; }

    [[nodiscard]] Vec3<T> CrossProduct(const Vec3<T> &v) const
    { return Vec3<T>(y * v.z - z * v.y, z * v.x - x * v.z, x * v.y - y * v.x); }

    void Normalize()
    {
        T l;
        l = Length();

        if (l == 0) {
            throw DivisionByZeroException();
        }

        x = x / l;
        y = y / l;
        z = z / l;
    }

    T DotProduct(const Vec3<T> &lhs, const Vec3<T> &rhs)
    {
        T out;
        out = lhs.x * rhs.x + lhs.y * rhs.y + lhs.z * rhs.z;
        return out;
    }

    const Vec3<T> CrossProduct(const Vec3<T> &lhs, const Vec3<T> &rhs)
    {
        Vec3<T> out;
        out.x = lhs.y * rhs.z - lhs.z * rhs.y;
        out.y = lhs.z * rhs.x - lhs.x * rhs.z;
        out.z = lhs.x * rhs.y - lhs.y * rhs.x;

        return out;
    }

    T x, y, z;
};

template <typename T> class Vec4
{
    public:
    Vec4()
    {
        x = 0;
        y = 0;
        z = 0;
        w = 1;
    }

    Vec4(const T &fx, const T &fy, const T &fz, const T &fw)
    {
        x = fx;
        y = fy;
        z = fz;
        w = fw;
    }

    Vec4(const Vec4 &v)
    {
        x = v.x;
        y = v.y;
        z = v.z;
        w = v.w;
    }

    Vec4 &operator=(const Vec4<T> &v) = default;

    bool operator==(const Vec4<T> &v) const
    {
        return  ((x == v.x) && (y == v.y) && (z == v.z) && (w == v.w));
    }

    bool operator!=(const Vec4<T> &v) const { return !(*this == v); }

    Vec4<T> operator+(const Vec4<T> &v) const { return Vec4(x + v.x, y + v.y, z + v.z, w + v.w); }

    Vec4<T> operator*(const Vec4<T> &v) const
    { return Vec4<T>(x * v.x, y * v.y, z * v.z, w * v.w); }

    Vec4<T> operator-(const Vec4<T> &v) const
    { return Vec4<T>(x - v.x, y - v.y, z - v.z, w - v.w); }

    Vec4<T> operator-() const { return Vec4<T>(-x, -y, -z, -w); }

    Vec4 &operator*=(const Vec4<T> &v)
    {
        x *= v.x;
        y *= v.y;
        z *= v.z;
        w *= v.w;
        return *this;
    }

    Vec4 &operator+=(const Vec4<T> &v)
    {
        x += v.x;
        y += v.y;
        z += v.z;
        w += v.w;
        return *this;
    }

    Vec4 &operator-=(const Vec4<T> &v)
    {
        x -= v.x;
        y -= v.y;
        z -= v.z;
        w -= v.w;
        return *this;
    }

    Vec4<T> operator/(const T &f) const
    {
        if (f == 0) {
            throw DivisionByZeroException();
        }

        return Vec4(x / f, y / f, z / f, w / f);
    }

    Vec4<T> operator*(const T &f) const { return Vec4<T>(x * f, y * f, z * f, w * f); }

    Vec4 &operator/=(const T &f)
    {
        if (f == 0) {
            throw DivisionByZeroException();
        }

        x = x / f;
        y = y / f;
        z = z / f;
        w = w / f;
        return *this;
    }

    Vec4 &operator*=(const T &f)
    {
        x = x * f;
        y = y * f;
        z = z * f;
        w = w * f;
        return *this;
    }

    Vec4<T> operator*(T f)
    { return Vec4(f * x, f * y, f * z, f * w); }

    T &operator[](int i) { return *(&x + i); }

    const T &operator[](int i) const { return *(&x + i); }

    void divide_xyz_by_w()
    {
        if (w == 0) {
            throw DivisionByZeroException();
        }

        x = x / w;
        y = y / w;
        z = z / w;
    }

    T x, y, z, w;
};

}

#endif
