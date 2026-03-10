

#ifndef TRIGONOMETRY_H
#define TRIGONOMETRY_H

#include "Vector.h"

namespace nux
{




Vec3 SphericalToCartesianXBaseDeg(float r, float theta, float phi);
Vec3 SphericalToCartesianXBaseRad(float r, float theta, float phi);





Vec3 SphericalToCartesianZBaseDeg(float r, float theta, float phi);
Vec3 SphericalToCartesianZBaseRad(float r, float theta, float phi);

Vec3 CartesianToSphericalXBaseRad(float x, float y, float z);
Vec3 CartesianToSphericalZBaseDeg(float x, float y, float z);

}

#endif
