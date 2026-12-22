#pragma once
#include <algorithm>
#include <cmath>
#include <sstream>
namespace nux
{

struct RGB;
struct RGBA;
struct HLS;
struct HSV;

struct RGB {
    float r, g, b;
    RGB(const float &_r, const float &_g, const float &_b) : r(_r), g(_g), b(_b) {}
    RGB(const RGBA &c);
    RGB(const int &hex);
};
struct RGBA {
    float r, g, b, a;
    RGBA(const float &_r, const float &_g, const float &_b, const float &_a)
        : r(_r), g(_g), b(_b), a(_a)
    {
    }
    RGBA(const float &_r, const float &_g, const float &_b) : r(_r), g(_g), b(_b), a(1.f) {}
    RGBA(const RGB &c);
};
struct HLS {
    float h, l, s;
};
struct HSV {
    float h, s, v;
};

inline RGB::RGB(const RGBA &c) : r(c.r), g(c.g), b(c.b) {}

inline RGB::RGB(const int &hex)
{
    r = static_cast<float>((hex >> 16) & 0xFF) / 255.0f;
    g = static_cast<float>((hex >> 8) & 0xFF) / 255.0f;
    b = static_cast<float>(hex & 0xFF) / 255.0f;
}

inline RGBA::RGBA(const RGB &c) : r(c.r), g(c.g), b(c.b), a(1.f) {}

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

inline void RGBtoHSV(float r, float g, float b, float &h, float &s, float &v)
{
    float mini, maxi, delta;

    mini = std::min({r, g, b});
    maxi = std::max({r, g, b});
    v    = maxi;

    delta = maxi - mini;

    if (maxi != 0) {
        s = delta / maxi;
    } else {

        s = 0;
        h = -1;
        return;
    }

    if (delta == 0) {
        h = 0;
        s = 0;
        return;
    }

    if (r == maxi)
        h = (g - b) / delta;
    else if (g == maxi)
        h = 2 + (b - r) / delta;
    else
        h = 4 + (r - g) / delta;

    h *= 60;

    if (h < 0)
        h += 360;

    h = h / 360.0f;
}

inline void HSVtoRGB(float &r, float &g, float &b, float h, float s, float v)
{
    int i;
    float f, p, q, t;

    h = h * 360.0f;

    if (s == 0) {

        r = g = b = v;
        return;
    }

    h /= 60.0f;
    i  = static_cast<int>(std::floor(h));
    f  = h - i;
    p  = v * (1 - s);
    q  = v * (1 - s * f);
    t  = v * (1 - s * (1 - f));

    switch (i) {
    case 0:
        r = v;
        g = t;
        b = p;
        break;
    case 1:
        r = q;
        g = v;
        b = p;
        break;
    case 2:
        r = p;
        g = v;
        b = t;
        break;
    case 3:
        r = p;
        g = q;
        b = v;
        break;
    case 4:
        r = t;
        g = p;
        b = v;
        break;
    default:
        r = v;
        g = p;
        b = q;
        break;
    }
}

inline static float HLStoRGB_(float rn1, float rn2, float huei)
{
    float hue = huei;

    if (hue > 360.0f)
        hue = hue - 360.0f;

    if (hue < 0.0f)
        hue = hue + 360.0f;

    if (hue < 60.0f)
        return rn1 + (rn2 - rn1) * hue / 60.0f;

    if (hue < 180.0f)
        return rn2;

    if (hue < 240.0f)
        return rn1 + (rn2 - rn1) * (240.0f - hue) / 60.0f;

    return rn1;
}

inline void HLStoRGB(float &r, float &g, float &b, float hue, float light, float satur)
{

    hue *= 360.0f;

    float rh, rl, rs, rm1, rm2;
    rh = rl = rs = 0;

    if (hue > 0)
        rh = hue;

    if (rh > 360.0f)
        rh = 360.0f;

    if (light > 0)
        rl = light;

    if (rl > 1)
        rl = 1;

    if (satur > 0)
        rs = satur;

    if (rs > 1)
        rs = 1.0f;

    if (rl <= 0.5f)
        rm2 = rl * (1.0f + rs);
    else
        rm2 = rl + rs - rl * rs;

    rm1 = 2.0f * rl - rm2;

    if (!rs) {
        r = rl;
        g = rl;
        b = rl;
        return;
    }

    r = HLStoRGB_(rm1, rm2, rh + 120);
    g = HLStoRGB_(rm1, rm2, rh);
    b = HLStoRGB_(rm1, rm2, rh - 120);
}

inline void RGBtoHLS(float rr, float gg, float bb, float &hue, float &light, float &satur)
{

    float rnorm, gnorm, bnorm, minval, maxval, msum, mdiff, r, g, b;
    r = g = b = 0;

    if (rr > 0)
        r = rr;

    if (r > 1)
        r = 1;

    if (gg > 0)
        g = gg;

    if (g > 1)
        g = 1;

    if (bb > 0)
        b = bb;

    if (b > 1)
        b = 1;

    minval = r;

    if (g < minval)
        minval = g;

    if (b < minval)
        minval = b;

    maxval = r;

    if (g > maxval)
        maxval = g;

    if (b > maxval)
        maxval = b;

    rnorm = gnorm = bnorm = 0;
    mdiff                 = maxval - minval;
    msum                  = maxval + minval;
    light                 = 0.5f * msum;

    if (maxval != minval) {
        rnorm = (maxval - r) / mdiff;
        gnorm = (maxval - g) / mdiff;
        bnorm = (maxval - b) / mdiff;
    } else {
        satur = hue = 0;
        return;
    }

    if (light < 0.5f)
        satur = mdiff / msum;
    else
        satur = mdiff / (2.0f - msum);

    if (r == maxval)
        hue = 60.0f * (6.0f + bnorm - gnorm);
    else if (g == maxval)
        hue = 60.0f * (2.0f + rnorm - bnorm);
    else
        hue = 60.0f * (4.0f + gnorm - rnorm);

    if (hue > 360)
        hue = hue - 360;

    hue = hue / 360.0f;
}

inline bool IsValidHex(std::string hex)
{
    static const std::string allowed_chars("0123456789abcdefABCDEF");

    if (hex.empty())
        return false;

    if (hex[0] == '#')
        hex.erase(hex.begin());

    switch (hex.length()) {
    case 3:
    case 4:
    case 6:
    case 8:
        return (hex.find_first_not_of(allowed_chars) == hex.npos);
    default:
        return false;
    }
}

inline int HexToInt(std::string const &hex)
{
    std::istringstream istr(hex);
    int ret;
    istr >> std::hex >> ret;

    return ret;
}

inline bool HexToRGBA(std::string hex, float &r, float &g, float &b, float &a)
{
    if (!IsValidHex(hex))
        return false;

    if (hex[0] == '#')
        hex.erase(hex.begin());

    a = 1.0f;

    if (hex.length() == 3 || hex.length() == 4) {
        r = HexToInt(hex.substr(0, 1) + hex.substr(0, 1)) / 255.0f;
        g = HexToInt(hex.substr(1, 1) + hex.substr(1, 1)) / 255.0f;
        b = HexToInt(hex.substr(2, 1) + hex.substr(2, 1)) / 255.0f;

        if (hex.length() == 4)
            a = HexToInt(hex.substr(3, 1) + hex.substr(3, 1)) / 255.0f;
    } else if (hex.length() == 6 || hex.length() == 8) {
        r = HexToInt(hex.substr(0, 2)) / 255.0f;
        g = HexToInt(hex.substr(2, 2)) / 255.0f;
        b = HexToInt(hex.substr(4, 2)) / 255.0f;

        if (hex.length() == 8)
            a = HexToInt(hex.substr(6, 2)) / 255.0f;
    }

    return true;
}
}