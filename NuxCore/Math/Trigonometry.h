

#ifndef TRIGONOMETRY_H
#define TRIGONOMETRY_H

#include "Vector.h"

namespace nux
{




Vec3<float> SphericalToCartesianXBaseDeg(float r, float theta, float phi);
Vec3<float> SphericalToCartesianXBaseRad(float r, float theta, float phi);





Vec3<float> SphericalToCartesianZBaseDeg(float r, float theta, float phi);
Vec3<float> SphericalToCartesianZBaseRad(float r, float theta, float phi);

Vec3<float> CartesianToSphericalXBaseRad(float x, float y, float z);
Vec3<float> CartesianToSphericalZBaseDeg(float x, float y, float z);

}

#endif
