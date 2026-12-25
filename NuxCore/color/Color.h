#pragma once

namespace nux
{

struct RGB;
struct RGBA;

struct RGB {
    float r, g, b;
    constexpr RGB(const float &_r, const float &_g, const float &_b) : r(_r), g(_g), b(_b) {}
    constexpr RGB(const RGBA &c);
    constexpr RGB(const int &hex);
};

struct RGBA {
    float r, g, b, a;
    constexpr RGBA(const float &_r, const float &_g, const float &_b, const float &_a)
        : r(_r), g(_g), b(_b), a(_a)
    {
    }
    constexpr RGBA(const float &_r, const float &_g, const float &_b) : r(_r), g(_g), b(_b), a(1.f)
    {
    }
    constexpr RGBA(const RGB &c);
};

constexpr RGB::RGB(const RGBA &c) : r(c.r), g(c.g), b(c.b) {}

constexpr RGB::RGB(const int &hex)
    : r(static_cast<float>((hex >> 16) & 0xFF) / 255.0f),
      g(static_cast<float>((hex >> 8) & 0xFF) / 255.0f),
      b(static_cast<float>(hex & 0xFF) / 255.0f)
{
}

constexpr RGBA::RGBA(const RGB &c) : r(c.r), g(c.g), b(c.b), a(1.f) {}

inline RGBA operator+(RGBA const &lhs, RGBA const &rhs)
{ return {lhs.r + rhs.r, lhs.g + rhs.g, lhs.b + rhs.b, lhs.a + rhs.a}; }

inline RGBA operator-(RGBA const &lhs, RGBA const &rhs)
{ return {lhs.r - rhs.r, lhs.g - rhs.g, lhs.b - rhs.b, lhs.a - rhs.a}; }

inline RGBA operator+(float scalar, RGBA const &c)
{ return RGBA(c.r + scalar, c.g + scalar, c.b + scalar, c.a + scalar); }

inline RGBA operator+(RGBA const &c, float scalar) { return scalar + c; }

inline RGBA operator-(float scalar, RGBA const &c)
{ return {scalar - c.r, scalar - c.g, scalar - c.b, scalar - c.a}; }

inline RGBA operator-(RGBA const &c, float scalar)
{ return {c.r - scalar, c.g - scalar, c.b - scalar, c.a - scalar}; }

inline RGBA operator*(float scalar, RGBA const &c)
{ return {c.r * scalar, c.g * scalar, c.b * scalar, c.a * scalar}; }

inline RGBA operator*(RGBA const &c, float scalar) { return scalar * c; }

inline bool operator==(const RGBA &lhs, const RGBA &rhs)
{ return lhs.r == rhs.r && lhs.g == rhs.g && lhs.b == rhs.b && lhs.a == rhs.a; }

inline bool operator!=(const RGBA &lhs, const RGBA &rhs) { return !(lhs == rhs); }

} // namespace nux
