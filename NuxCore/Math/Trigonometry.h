

#ifndef TRIGONOMETRY_H
#define TRIGONOMETRY_H

#include "Math/MathUtility.h"
#include "Math/Vector.h"
#include "Vector.h"
#include <cmath>

namespace nux
{

Vec3<float> SphericalToCartesianXBaseDeg(float r, float theta, float phi)
{
    Vec3<float> v;
    v.x = r * std::cos(theta * pi / 180.0f) * std::sin(phi * pi / 180.0f);
    v.y = r * std::sin(theta * pi / 180.0f) * std::sin(phi * pi / 180.0f);
    v.z = r * std::cos(phi * pi / 180.0f);
    return v;
}

Vec3<float> SphericalToCartesianXBaseRad(float r, float theta, float phi)
{
    Vec3<float> v;
    v.x = r * std::cos(theta) * std::sin(phi);
    v.y = r * std::sin(theta) * std::sin(phi);
    v.z = r * std::cos(phi);
    return v;
}

Vec3<float> SphericalToCartesianZBaseDeg(float r, float theta, float phi)
{
    Vec3<float> v;
    v.z = r * std::cos(theta * pi / 180.0f) * std::sin(phi * pi / 180.0f);
    v.x = r * std::sin(theta * pi / 180.0f) * std::sin(phi * pi / 180.0f);
    v.y = r * std::cos(phi * pi / 180.0f);
    return v;
}

Vec3<float> SphericalToCartesianZBaseRad(float r, float theta, float phi)
{
    Vec3<float> v;
    v.z = r * std::cos(theta) * std::sin(phi);
    v.x = r * std::sin(theta) * std::sin(phi);
    v.y = r * std::cos(phi);
    return v;
}

Vec3<float> CartesianToSphericalXBaseRad(float x, float y, float z)
{
    float r, theta, phi;
    r     = std::sqrt(x * x + y * y + z * z);
    theta = std::atan(y / x);
    phi   = std::acos(z / r);
    return Vec3<float>(r, theta, phi);
}

Vec3<float> CartesianToSphericalZBaseDeg(float x, float y, float z)
{
    float r, theta, phi;
    r     = std::sqrt(x * x + y * y + z * z);
    theta = std::atan(x / z);
    phi   = std::acos(y / r);
    return Vec3<float>(r, theta, phi);
}
}

#endif
