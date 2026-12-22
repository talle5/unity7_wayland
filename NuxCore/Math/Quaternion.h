

#ifndef QUATERNION_H
#define QUATERNION_H

#include "Math/Matrix4.h"
#include "Vector.h"

namespace nux
{


class Quaternion
{
    public:
    Quaternion();
    Quaternion(const Quaternion &s);
    Quaternion(const Vec3<float> &vec, float angle);
    Quaternion(const Vec4<float> &vec);



    Quaternion(float axis_x, float axis_y, float axis_z, float angle_radian);

    Quaternion(float euler_x, float euler_y, float euler_z);
    ~Quaternion();

    Quaternion &operator=(const Quaternion &quat);


    Quaternion operator+(const Quaternion &quat) const;
    Quaternion operator-(const Quaternion &quat) const;
    Quaternion operator*(const Quaternion &quat) const;
    Quaternion operator*(const float &f) const;
    Quaternion operator/(const float &f) const;


    Quaternion &operator+=(const Quaternion &quat);
    Quaternion &operator-=(const Quaternion &quat);
    Quaternion &operator*=(const Quaternion &quat);
    Quaternion &operator*=(const float &f);
    Quaternion &operator/=(const float &f);


    Quaternion operator+() const;
    Quaternion operator-() const;


    bool operator==(const Quaternion &) const;
    bool operator!=(const Quaternion &) const;

    void Conjugate();
    void Inverse();
    void Normalize();
    [[nodiscard]] float DotProduct(const Quaternion &quat) const;
    [[nodiscard]] float Length() const;

    void GetAngleAxis(Vec3<float> &axis,
                      float &angle_radian) const;


    [[nodiscard]] Matrix4 GetMatrix() const;

    float x, y, z, w;

    friend Quaternion operator*(float f, const Quaternion &quat);

    private:

    void FromAngleAxis(float axis_x, float axis_y, float axis_z, float angle_radian);


    void FromEulerZXY(float euler_x, float euler_y, float euler_z);
};

}

#endif
