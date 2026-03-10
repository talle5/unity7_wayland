

#include "Trigonometry.h"

#include "../NuxCore/Math/MathUtility.h"
#include "../NuxCore/Math/Vector.h"
#include "Vector.h"
#include <cmath>

namespace nux
{

Vec3 SphericalToCartesianXBaseDeg(float r, float theta, float phi)
{
    Vec3 v;
    v.x = r * std::cos(theta * pi / 180.0f) * std::sin(phi * pi / 180.0f);
    v.y = r * std::sin(theta * pi / 180.0f) * std::sin(phi * pi / 180.0f);
    v.z = r * std::cos(phi * pi / 180.0f);
    return v;
}

Vec3 SphericalToCartesianXBaseRad(float r, float theta, float phi)
{
    Vec3 v;
    v.x = r * std::cos(theta) * std::sin(phi);
    v.y = r * std::sin(theta) * std::sin(phi);
    v.z = r * std::cos(phi);
    return v;
}

Vec3 SphericalToCartesianZBaseDeg(float r, float theta, float phi)
{
    Vec3 v;
    v.z = r * std::cos(theta * pi / 180.0f) * std::sin(phi * pi / 180.0f);
    v.x = r * std::sin(theta * pi / 180.0f) * std::sin(phi * pi / 180.0f);
    v.y = r * std::cos(phi * pi / 180.0f);
    return v;
}

Vec3 SphericalToCartesianZBaseRad(float r, float theta, float phi)
{
    Vec3 v;
    v.z = r * std::cos(theta) * std::sin(phi);
    v.x = r * std::sin(theta) * std::sin(phi);
    v.y = r * std::cos(phi);
    return v;
}

Vec3 CartesianToSphericalXBaseRad(float x, float y, float z)
{
    float r, theta, phi;
    r     = std::sqrt(x * x + y * y + z * z);
    theta = std::atan(y / x);
    phi   = std::acos(z / r);
    return Vec3(r, theta, phi);
}

Vec3 CartesianToSphericalZBaseDeg(float x, float y, float z)
{
    float r, theta, phi;
    r     = std::sqrt(x * x + y * y + z * z);
    theta = std::atan(x / z);
    phi   = std::acos(y / r);
    return Vec3(r, theta, phi);
}

}
