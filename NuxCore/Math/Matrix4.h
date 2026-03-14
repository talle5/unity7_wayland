
#ifndef MATRIX4_H
#define MATRIX4_H

#include "MathUtility.h"
#include "Vector.h"

namespace nux
{
template <typename T> class Matrix4x4
{
    public:
    T m[4][4];

    Matrix4x4() { Identity(); }

    Matrix4x4(const Matrix4x4 &M)
    {
        m[0][0] = M.m[0][0];
        m[0][1] = M.m[0][1];
        m[0][2] = M.m[0][2];
        m[0][3] = M.m[0][3];
        m[1][0] = M.m[1][0];
        m[1][1] = M.m[1][1];
        m[1][2] = M.m[1][2];
        m[1][3] = M.m[1][3];
        m[2][0] = M.m[2][0];
        m[2][1] = M.m[2][1];
        m[2][2] = M.m[2][2];
        m[2][3] = M.m[2][3];
        m[3][0] = M.m[3][0];
        m[3][1] = M.m[3][1];
        m[3][2] = M.m[3][2];
        m[3][3] = M.m[3][3];
    }

    Matrix4x4(T a00, T a01, T a02, T a03, T a10, T a11, T a12, T a13, T a20, T a21, T a22, T a23,
              T a30, T a31, T a32, T a33)
    {
        m[0][0] = a00;
        m[0][1] = a01;
        m[0][2] = a02;
        m[0][3] = a03;
        m[1][0] = a10;
        m[1][1] = a11;
        m[1][2] = a12;
        m[1][3] = a13;
        m[2][0] = a20;
        m[2][1] = a21;
        m[2][2] = a22;
        m[2][3] = a23;
        m[3][0] = a30;
        m[3][1] = a31;
        m[3][2] = a32;
        m[3][3] = a33;
    }

    Matrix4x4 &operator=(const Matrix4x4 &M)
    {
        m[0][0] = M.m[0][0];
        m[0][1] = M.m[0][1];
        m[0][2] = M.m[0][2];
        m[0][3] = M.m[0][3];
        m[1][0] = M.m[1][0];
        m[1][1] = M.m[1][1];
        m[1][2] = M.m[1][2];
        m[1][3] = M.m[1][3];
        m[2][0] = M.m[2][0];
        m[2][1] = M.m[2][1];
        m[2][2] = M.m[2][2];
        m[2][3] = M.m[2][3];
        m[3][0] = M.m[3][0];
        m[3][1] = M.m[3][1];
        m[3][2] = M.m[3][2];
        m[3][3] = M.m[3][3];

        return (*this);
    }

    bool operator==(const Matrix4x4 &M)
    {
        for (int i = 0; i < 4; i++)
            for (int j = 0; j < 4; j++) {
                if (m[i][j] != M.m[i][j])
                    return false;
            }

        return true;
    }

    Matrix4x4 operator*(const Matrix4x4 &iM) const
    {
        Matrix4x4 oM;

        oM.m[0][0] = m[0][0] * iM.m[0][0] + m[0][1] * iM.m[1][0] + m[0][2] * iM.m[2][0]
                     + m[0][3] * iM.m[3][0];
        oM.m[0][1] = m[0][0] * iM.m[0][1] + m[0][1] * iM.m[1][1] + m[0][2] * iM.m[2][1]
                     + m[0][3] * iM.m[3][1];
        oM.m[0][2] = m[0][0] * iM.m[0][2] + m[0][1] * iM.m[1][2] + m[0][2] * iM.m[2][2]
                     + m[0][3] * iM.m[3][2];
        oM.m[0][3] = m[0][0] * iM.m[0][3] + m[0][1] * iM.m[1][3] + m[0][2] * iM.m[2][3]
                     + m[0][3] * iM.m[3][3];

        oM.m[1][0] = m[1][0] * iM.m[0][0] + m[1][1] * iM.m[1][0] + m[1][2] * iM.m[2][0]
                     + m[1][3] * iM.m[3][0];
        oM.m[1][1] = m[1][0] * iM.m[0][1] + m[1][1] * iM.m[1][1] + m[1][2] * iM.m[2][1]
                     + m[1][3] * iM.m[3][1];
        oM.m[1][2] = m[1][0] * iM.m[0][2] + m[1][1] * iM.m[1][2] + m[1][2] * iM.m[2][2]
                     + m[1][3] * iM.m[3][2];
        oM.m[1][3] = m[1][0] * iM.m[0][3] + m[1][1] * iM.m[1][3] + m[1][2] * iM.m[2][3]
                     + m[1][3] * iM.m[3][3];

        oM.m[2][0] = m[2][0] * iM.m[0][0] + m[2][1] * iM.m[1][0] + m[2][2] * iM.m[2][0]
                     + m[2][3] * iM.m[3][0];
        oM.m[2][1] = m[2][0] * iM.m[0][1] + m[2][1] * iM.m[1][1] + m[2][2] * iM.m[2][1]
                     + m[2][3] * iM.m[3][1];
        oM.m[2][2] = m[2][0] * iM.m[0][2] + m[2][1] * iM.m[1][2] + m[2][2] * iM.m[2][2]
                     + m[2][3] * iM.m[3][2];
        oM.m[2][3] = m[2][0] * iM.m[0][3] + m[2][1] * iM.m[1][3] + m[2][2] * iM.m[2][3]
                     + m[2][3] * iM.m[3][3];

        oM.m[3][0] = m[3][0] * iM.m[0][0] + m[3][1] * iM.m[1][0] + m[3][2] * iM.m[2][0]
                     + m[3][3] * iM.m[3][0];
        oM.m[3][1] = m[3][0] * iM.m[0][1] + m[3][1] * iM.m[1][1] + m[3][2] * iM.m[2][1]
                     + m[3][3] * iM.m[3][1];
        oM.m[3][2] = m[3][0] * iM.m[0][2] + m[3][1] * iM.m[1][2] + m[3][2] * iM.m[2][2]
                     + m[3][3] * iM.m[3][2];
        oM.m[3][3] = m[3][0] * iM.m[0][3] + m[3][1] * iM.m[1][3] + m[3][2] * iM.m[2][3]
                     + m[3][3] * iM.m[3][3];

        return oM;
    }

    Matrix4x4 operator+(const Matrix4x4 &iM) const
    {
        Matrix4x4 oM;

        oM.m[0][0] = m[0][0] + iM.m[0][0];
        oM.m[0][1] = m[0][1] + iM.m[0][1];
        oM.m[0][2] = m[0][2] + iM.m[0][2];
        oM.m[0][3] = m[0][3] + iM.m[0][3];
        oM.m[1][0] = m[1][0] + iM.m[1][0];
        oM.m[1][1] = m[1][1] + iM.m[1][1];
        oM.m[1][2] = m[1][2] + iM.m[1][2];
        oM.m[1][3] = m[1][3] + iM.m[1][3];
        oM.m[2][0] = m[2][0] + iM.m[2][0];
        oM.m[2][1] = m[2][1] + iM.m[2][1];
        oM.m[2][2] = m[2][2] + iM.m[2][2];
        oM.m[2][3] = m[2][3] + iM.m[2][3];
        oM.m[3][0] = m[3][0] + iM.m[3][0];
        oM.m[3][1] = m[3][1] + iM.m[3][1];
        oM.m[3][2] = m[3][2] + iM.m[3][2];
        oM.m[3][3] = m[3][3] + iM.m[3][3];

        return oM;
    }

    Matrix4x4 operator-(const Matrix4x4 &iM) const
    {
        Matrix4x4 oM;

        oM.m[0][0] = m[0][0] - iM.m[0][0];
        oM.m[0][1] = m[0][1] - iM.m[0][1];
        oM.m[0][2] = m[0][2] - iM.m[0][2];
        oM.m[0][3] = m[0][3] - iM.m[0][3];
        oM.m[1][0] = m[1][0] - iM.m[1][0];
        oM.m[1][1] = m[1][1] - iM.m[1][1];
        oM.m[1][2] = m[1][2] - iM.m[1][2];
        oM.m[1][3] = m[1][3] - iM.m[1][3];
        oM.m[2][0] = m[2][0] - iM.m[2][0];
        oM.m[2][1] = m[2][1] - iM.m[2][1];
        oM.m[2][2] = m[2][2] - iM.m[2][2];
        oM.m[2][3] = m[2][3] - iM.m[2][3];
        oM.m[3][0] = m[3][0] - iM.m[3][0];
        oM.m[3][1] = m[3][1] - iM.m[3][1];
        oM.m[3][2] = m[3][2] - iM.m[3][2];
        oM.m[3][3] = m[3][3] - iM.m[3][3];

        return oM;
    }

    Matrix4x4 &operator*=(const Matrix4x4 &iM) const
    {
        Matrix4x4 oM;

        oM.m[0][0] = m[0][0] * iM.m[0][0] + m[0][1] * iM.m[1][0] + m[0][2] * iM.m[2][0]
                     + m[0][3] * iM.m[3][0];
        oM.m[1][0] = m[1][0] * iM.m[0][0] + m[1][1] * iM.m[1][0] + m[1][2] * iM.m[2][0]
                     + m[1][3] * iM.m[3][0];
        oM.m[2][0] = m[2][0] * iM.m[0][0] + m[2][1] * iM.m[1][0] + m[2][2] * iM.m[2][0]
                     + m[2][3] * iM.m[3][0];
        oM.m[3][0] = m[3][0] * iM.m[0][0] + m[3][1] * iM.m[1][0] + m[3][2] * iM.m[2][0]
                     + m[3][3] * iM.m[3][0];

        oM.m[0][1] = m[0][0] * iM.m[0][1] + m[0][1] * iM.m[1][1] + m[0][2] * iM.m[2][1]
                     + m[0][3] * iM.m[3][1];
        oM.m[1][1] = m[1][0] * iM.m[0][1] + m[1][1] * iM.m[1][1] + m[1][2] * iM.m[2][1]
                     + m[1][3] * iM.m[3][1];
        oM.m[2][1] = m[2][0] * iM.m[0][1] + m[2][1] * iM.m[1][1] + m[2][2] * iM.m[2][1]
                     + m[2][3] * iM.m[3][1];
        oM.m[3][1] = m[3][0] * iM.m[0][1] + m[3][1] * iM.m[1][1] + m[3][2] * iM.m[2][1]
                     + m[3][3] * iM.m[3][1];

        oM.m[0][2] = m[0][0] * iM.m[0][2] + m[0][1] * iM.m[1][2] + m[0][2] * iM.m[2][2]
                     + m[0][3] * iM.m[3][2];
        oM.m[1][2] = m[1][0] * iM.m[0][2] + m[1][1] * iM.m[1][2] + m[1][2] * iM.m[2][2]
                     + m[1][3] * iM.m[3][2];
        oM.m[2][2] = m[2][0] * iM.m[0][2] + m[2][1] * iM.m[1][2] + m[2][2] * iM.m[2][2]
                     + m[2][3] * iM.m[3][2];
        oM.m[3][2] = m[3][0] * iM.m[0][2] + m[3][1] * iM.m[1][2] + m[3][2] * iM.m[2][2]
                     + m[3][3] * iM.m[3][2];

        oM.m[0][3] = m[0][0] * iM.m[0][3] + m[0][1] * iM.m[1][3] + m[0][2] * iM.m[2][3]
                     + m[0][3] * iM.m[3][3];
        oM.m[1][3] = m[1][0] * iM.m[0][3] + m[1][1] * iM.m[1][3] + m[1][2] * iM.m[2][3]
                     + m[1][3] * iM.m[3][3];
        oM.m[2][3] = m[2][0] * iM.m[0][3] + m[2][1] * iM.m[1][3] + m[2][2] * iM.m[2][3]
                     + m[2][3] * iM.m[3][3];
        oM.m[3][3] = m[3][0] * iM.m[0][3] + m[3][1] * iM.m[1][3] + m[3][2] * iM.m[2][3]
                     + m[3][3] * iM.m[3][3];

        *this = oM;
        return *this;
    }

    Matrix4x4 &operator+=(const Matrix4x4 &iM) const
    {
        Matrix4x4 oM;

        oM.m[0][0] = m[0][0] + iM.m[0][0];
        oM.m[0][1] = m[0][1] + iM.m[0][1];
        oM.m[0][2] = m[0][2] + iM.m[0][2];
        oM.m[0][3] = m[0][3] + iM.m[0][3];
        oM.m[1][0] = m[1][0] + iM.m[1][0];
        oM.m[1][1] = m[1][1] + iM.m[1][1];
        oM.m[1][2] = m[1][2] + iM.m[1][2];
        oM.m[1][3] = m[1][3] + iM.m[1][3];
        oM.m[2][0] = m[2][0] + iM.m[2][0];
        oM.m[2][1] = m[2][1] + iM.m[2][1];
        oM.m[2][2] = m[2][2] + iM.m[2][2];
        oM.m[2][3] = m[2][3] + iM.m[2][3];
        oM.m[3][0] = m[3][0] + iM.m[3][0];
        oM.m[3][1] = m[3][1] + iM.m[3][1];
        oM.m[3][2] = m[3][2] + iM.m[3][2];
        oM.m[3][3] = m[3][3] + iM.m[3][3];

        *this = oM;
        return *this;
    }

    Matrix4x4 &operator-=(const Matrix4x4 &iM) const
    {
        Matrix4x4 oM;

        oM.m[0][0] = m[0][0] - iM.m[0][0];
        oM.m[0][1] = m[0][1] - iM.m[0][1];
        oM.m[0][2] = m[0][2] - iM.m[0][2];
        oM.m[0][3] = m[0][3] - iM.m[0][3];
        oM.m[1][0] = m[1][0] - iM.m[1][0];
        oM.m[1][1] = m[1][1] - iM.m[1][1];
        oM.m[1][2] = m[1][2] - iM.m[1][2];
        oM.m[1][3] = m[1][3] - iM.m[1][3];
        oM.m[2][0] = m[2][0] - iM.m[2][0];
        oM.m[2][1] = m[2][1] - iM.m[2][1];
        oM.m[2][2] = m[2][2] - iM.m[2][2];
        oM.m[2][3] = m[2][3] - iM.m[2][3];
        oM.m[3][0] = m[3][0] - iM.m[3][0];
        oM.m[3][1] = m[3][1] - iM.m[3][1];
        oM.m[3][2] = m[3][2] - iM.m[3][2];
        oM.m[3][3] = m[3][3] - iM.m[3][3];

        *this = oM;
        return *this;
    }

    Matrix4x4 operator*(const T &f) const
    {
        Matrix4x4 oM;

        oM.m[0][0] = m[0][0] * f;
        oM.m[0][1] = m[0][1] * f;
        oM.m[0][2] = m[0][2] * f;
        oM.m[0][3] = m[0][3] * f;
        oM.m[1][0] = m[1][0] * f;
        oM.m[1][1] = m[1][1] * f;
        oM.m[1][2] = m[1][2] * f;
        oM.m[1][3] = m[1][3] * f;
        oM.m[2][0] = m[2][0] * f;
        oM.m[2][1] = m[2][1] * f;
        oM.m[2][2] = m[2][2] * f;
        oM.m[2][3] = m[2][3] * f;
        oM.m[3][0] = m[3][0] * f;
        oM.m[3][1] = m[3][1] * f;
        oM.m[3][2] = m[3][2] * f;
        oM.m[3][3] = m[3][3] * f;

        return oM;
    }

    Matrix4x4 operator/(const T &f) const
    {
        Matrix4x4 oM;

        oM.m[0][0] = m[0][0] / f;
        oM.m[0][1] = m[0][1] / f;
        oM.m[0][2] = m[0][2] / f;
        oM.m[0][3] = m[0][3] / f;
        oM.m[1][0] = m[1][0] / f;
        oM.m[1][1] = m[1][1] / f;
        oM.m[1][2] = m[1][2] / f;
        oM.m[1][3] = m[1][3] / f;
        oM.m[2][0] = m[2][0] / f;
        oM.m[2][1] = m[2][1] / f;
        oM.m[2][2] = m[2][2] / f;
        oM.m[2][3] = m[2][3] / f;
        oM.m[3][0] = m[3][0] / f;
        oM.m[3][1] = m[3][1] / f;
        oM.m[3][2] = m[3][2] / f;
        oM.m[3][3] = m[3][3] / f;

        return oM;
    }

    Matrix4x4 operator*=(const T &f) const
    {
        Matrix4x4 oM;

        oM.m[0][0] = m[0][0] * f;
        oM.m[0][1] = m[0][1] * f;
        oM.m[0][2] = m[0][2] * f;
        oM.m[0][3] = m[0][3] * f;
        oM.m[1][0] = m[1][0] * f;
        oM.m[1][1] = m[1][1] * f;
        oM.m[1][2] = m[1][2] * f;
        oM.m[1][3] = m[1][3] * f;
        oM.m[2][0] = m[2][0] * f;
        oM.m[2][1] = m[2][1] * f;
        oM.m[2][2] = m[2][2] * f;
        oM.m[2][3] = m[2][3] * f;
        oM.m[3][0] = m[3][0] * f;
        oM.m[3][1] = m[3][1] * f;
        oM.m[3][2] = m[3][2] * f;
        oM.m[3][3] = m[3][3] * f;

        *this = oM;
        return *this;
    }

    Matrix4x4 operator/=(const T &f) const
    {
        Matrix4x4 oM;

        oM.m[0][0] = m[0][0] / f;
        oM.m[0][1] = m[0][1] / f;
        oM.m[0][2] = m[0][2] / f;
        oM.m[0][3] = m[0][3] / f;
        oM.m[1][0] = m[1][0] / f;
        oM.m[1][1] = m[1][1] / f;
        oM.m[1][2] = m[1][2] / f;
        oM.m[1][3] = m[1][3] / f;
        oM.m[2][0] = m[2][0] / f;
        oM.m[2][1] = m[2][1] / f;
        oM.m[2][2] = m[2][2] / f;
        oM.m[2][3] = m[2][3] / f;
        oM.m[3][0] = m[3][0] / f;
        oM.m[3][1] = m[3][1] / f;
        oM.m[3][2] = m[3][2] / f;
        oM.m[3][3] = m[3][3] / f;

        *this = oM;
        return *this;
    }

    Vec4<T> operator*(const Vec4<T> &V) const
    {
        Vec4<T> oV;

        oV.x = V.x * m[0][0] + V.y * m[0][1] + V.z * m[0][2] + V.w * m[0][3];
        oV.y = V.x * m[1][0] + V.y * m[1][1] + V.z * m[1][2] + V.w * m[1][3];
        oV.z = V.x * m[2][0] + V.y * m[2][1] + V.z * m[2][2] + V.w * m[2][3];
        oV.w = V.x * m[3][0] + V.y * m[3][1] + V.z * m[3][2] + V.w * m[3][3];

        return oV;
    }



    Matrix4x4 operator-()
    {
        Matrix4x4 oM;

        oM.m[0][0] = -m[0][0];
        oM.m[0][1] = -m[0][1];
        oM.m[0][2] = -m[0][2];
        oM.m[0][3] = -m[0][3];

        oM.m[1][0] = -m[1][0];
        oM.m[1][1] = -m[1][1];
        oM.m[1][2] = -m[1][2];
        oM.m[1][3] = -m[1][3];

        oM.m[2][0] = -m[2][0];
        oM.m[2][1] = -m[2][1];
        oM.m[2][2] = -m[2][2];
        oM.m[2][3] = -m[2][3];

        oM.m[3][0] = -m[3][0];
        oM.m[3][1] = -m[3][1];
        oM.m[3][2] = -m[3][2];
        oM.m[3][3] = -m[3][3];

        return oM;
    }

    T &operator()(unsigned int i, unsigned int j) { return m[i][j]; }

    T operator()(unsigned int i, unsigned int j) const { return m[i][j]; }

    operator T *() { return reinterpret_cast<T *>(&m); }

    operator const T *() const { return reinterpret_cast<const T *>(&m); }

    void Zero()
    {
        m[0][0] = 0.0;
        m[0][1] = 0.0;
        m[0][2] = 0.0;
        m[0][3] = 0.0;
        m[1][0] = 0.0;
        m[1][1] = 0.0;
        m[1][2] = 0.0;
        m[1][3] = 0.0;
        m[2][0] = 0.0;
        m[2][1] = 0.0;
        m[2][2] = 0.0;
        m[2][3] = 0.0;
        m[3][0] = 0.0;
        m[3][1] = 0.0;
        m[3][2] = 0.0;
        m[3][3] = 0.0;
    }

    void Identity()
    {
        m[0][0] = 1.0;
        m[0][1] = 0.0;
        m[0][2] = 0.0;
        m[0][3] = 0.0;
        m[1][0] = 0.0;
        m[1][1] = 1.0;
        m[1][2] = 0.0;
        m[1][3] = 0.0;
        m[2][0] = 0.0;
        m[2][1] = 0.0;
        m[2][2] = 1.0;
        m[2][3] = 0.0;
        m[3][0] = 0.0;
        m[3][1] = 0.0;
        m[3][2] = 0.0;
        m[3][3] = 1.0;
    }

    void Translate(T x, T y, T z)
    {
        Identity();
        m[0][3] = x;
        m[1][3] = y;
        m[2][3] = z;
    }

    void Transpose()
    {
        for (int i = 0; i < 4; i++) {
            for (int j = 0; j < i; j++) {
                T t     = m[i][j];
                m[i][j] = m[j][i];
                m[j][i] = t;
            }
        }
    }

    void Rotate_x(T angle)
    {
        Identity();

        m[0][0] = 1.0f;
        m[1][0] = 0.0f;
        m[2][0] = 0.0f;
        m[3][0] = 0.0f;

        m[0][1] = 0.0f;
        m[1][1] = static_cast<T>(cos(angle));
        m[2][1] = static_cast<T>(sin(angle));
        m[3][1] = 0.0f;

        m[0][2] = 0.0f;
        m[1][2] = static_cast<T>(-sin(angle));
        m[2][2] = static_cast<T>(cos(angle));
        m[3][2] = 0.0f;

        m[0][3] = 0.0f;
        m[1][3] = 0.0f;
        m[2][3] = 0.0f;
        m[3][3] = 1.0f;
    }

    void Rotate_y(T angle)
    {
        Identity();

        m[0][0] = (T)cos(angle);
        m[1][0] = 0.0f;
        m[2][0] = (T)-sin(angle);
        m[3][0] = 0.0f;

        m[0][1] = 0.0f;
        m[1][1] = 1.0f;
        m[2][1] = 0.0f;
        m[3][1] = 0.0f;

        m[0][2] = (T)sin(angle);
        m[1][2] = 0.0f;
        m[2][2] = (T)cos(angle);
        m[3][2] = 0.0f;

        m[0][3] = 0.0f;
        m[1][3] = 0.0f;
        m[2][3] = 0.0f;
        m[3][3] = 1.0f;
    }

    void Rotate_z(T angle)
    {
        Identity();

        m[0][0] = (T)cos(angle);
        m[1][0] = (T)sin(angle);
        m[2][0] = 0.0f;
        m[3][0] = 0.0f;

        m[0][1] = (T)-sin(angle);
        m[1][1] = (T)cos(angle);
        m[2][1] = 0.0f;
        m[3][1] = 0.0f;

        m[0][2] = 0.0f;
        m[1][2] = 0.0f;
        m[2][2] = 1.0f;
        m[3][2] = 0.0f;

        m[0][3] = 0.0f;
        m[1][3] = 0.0f;
        m[2][3] = 0.0f;
        m[3][3] = 1.0f;
    }

    void Scale(T sx, T sy, T sz)
    {
        Identity();

        m[0][0] = sx;
        m[1][0] = 0.0f;
        m[2][0] = 0.0f;
        m[3][0] = 0.0f;

        m[0][1] = 0.0f;
        m[1][1] = sy;
        m[2][1] = 0.0f;
        m[3][1] = 0.0f;

        m[0][2] = 0.0f;
        m[1][2] = 0.0f;
        m[2][2] = sz;
        m[3][2] = 0.0f;

        m[0][3] = 0.0f;
        m[1][3] = 0.0f;
        m[2][3] = 0.0f;
        m[3][3] = 1.0f;
    }

    [[nodiscard]] T Trace() const { return m[0][0] + m[1][1] + m[2][2] + m[3][3]; }

    [[nodiscard]] T Determinant() const
    {
        const T &m00 = m[0][0];
        const T &m01 = m[0][1];
        const T &m02 = m[0][2];
        const T &m03 = m[0][3];
        const T &m10 = m[1][0];
        const T &m11 = m[1][1];
        const T &m12 = m[1][2];
        const T &m13 = m[1][3];
        const T &m20 = m[2][0];
        const T &m21 = m[2][1];
        const T &m22 = m[2][2];
        const T &m23 = m[2][3];
        const T &m30 = m[3][0];
        const T &m31 = m[3][1];
        const T &m32 = m[3][2];
        const T &m33 = m[3][3];

        T det = m03 * m12 * m21 * m30 - m02 * m13 * m21 * m30 - m03 * m11 * m22 * m30
                + m01 * m13 * m22 * m30 + m02 * m11 * m23 * m30 - m01 * m12 * m23 * m30
                - m03 * m12 * m20 * m31 + m02 * m13 * m20 * m31 + m03 * m10 * m22 * m31
                - m00 * m13 * m22 * m31 - m02 * m10 * m23 * m31 + m00 * m12 * m23 * m31
                + m03 * m11 * m20 * m32 - m01 * m13 * m20 * m32 - m03 * m10 * m21 * m32
                + m00 * m13 * m21 * m32 + m01 * m10 * m23 * m32 - m00 * m11 * m23 * m32
                - m02 * m11 * m20 * m33 + m01 * m12 * m20 * m33 + m02 * m10 * m21 * m33
                - m00 * m12 * m21 * m33 - m01 * m10 * m22 * m33 + m00 * m11 * m22 * m33;

        return det;
    }

    void Inverse()
    {
        T det = Determinant();

        if (det == T(0)) {

#ifdef NUX_DEBUG
            NUX_HARDWARE_BREAK;
#endif
            return;
        }

        const T &m00 = m[0][0];

        const T &m01 = m[0][1];

        const T &m02 = m[0][2];

        const T &m03 = m[0][3];

        const T &m10 = m[1][0];

        const T &m11 = m[1][1];

        const T &m12 = m[1][2];

        const T &m13 = m[1][3];

        const T &m20 = m[2][0];

        const T &m21 = m[2][1];

        const T &m22 = m[2][2];

        const T &m23 = m[2][3];

        const T &m30 = m[3][0];

        const T &m31 = m[3][1];

        const T &m32 = m[3][2];

        const T &m33 = m[3][3];

        Matrix4x4 Temp;

        Temp.m[0][0] = m12 * m23 * m31 - m13 * m22 * m31 + m13 * m21 * m32 - m11 * m23 * m32
                       - m12 * m21 * m33 + m11 * m22 * m33;

        Temp.m[0][1] = m03 * m22 * m31 - m02 * m23 * m31 - m03 * m21 * m32 + m01 * m23 * m32
                       + m02 * m21 * m33 - m01 * m22 * m33;

        Temp.m[0][2] = m02 * m13 * m31 - m03 * m12 * m31 + m03 * m11 * m32 - m01 * m13 * m32
                       - m02 * m11 * m33 + m01 * m12 * m33;

        Temp.m[0][3] = m03 * m12 * m21 - m02 * m13 * m21 - m03 * m11 * m22 + m01 * m13 * m22
                       + m02 * m11 * m23 - m01 * m12 * m23;

        Temp.m[1][0] = m13 * m22 * m30 - m12 * m23 * m30 - m13 * m20 * m32 + m10 * m23 * m32
                       + m12 * m20 * m33 - m10 * m22 * m33;

        Temp.m[1][1] = m02 * m23 * m30 - m03 * m22 * m30 + m03 * m20 * m32 - m00 * m23 * m32
                       - m02 * m20 * m33 + m00 * m22 * m33;

        Temp.m[1][2] = m03 * m12 * m30 - m02 * m13 * m30 - m03 * m10 * m32 + m00 * m13 * m32
                       + m02 * m10 * m33 - m00 * m12 * m33;

        Temp.m[1][3] = m02 * m13 * m20 - m03 * m12 * m20 + m03 * m10 * m22 - m00 * m13 * m22
                       - m02 * m10 * m23 + m00 * m12 * m23;

        Temp.m[2][0] = m11 * m23 * m30 - m13 * m21 * m30 + m13 * m20 * m31 - m10 * m23 * m31
                       - m11 * m20 * m33 + m10 * m21 * m33;

        Temp.m[2][1] = m03 * m21 * m30 - m01 * m23 * m30 - m03 * m20 * m31 + m00 * m23 * m31
                       + m01 * m20 * m33 - m00 * m21 * m33;

        Temp.m[2][2] = m01 * m13 * m30 - m03 * m11 * m30 + m03 * m10 * m31 - m00 * m13 * m31
                       - m01 * m10 * m33 + m00 * m11 * m33;

        Temp.m[2][3] = m03 * m11 * m20 - m01 * m13 * m20 - m03 * m10 * m21 + m00 * m13 * m21
                       + m01 * m10 * m23 - m00 * m11 * m23;

        Temp.m[3][0] = m12 * m21 * m30 - m11 * m22 * m30 - m12 * m20 * m31 + m10 * m22 * m31
                       + m11 * m20 * m32 - m10 * m21 * m32;

        Temp.m[3][1] = m01 * m22 * m30 - m02 * m21 * m30 + m02 * m20 * m31 - m00 * m22 * m31
                       - m01 * m20 * m32 + m00 * m21 * m32;

        Temp.m[3][2] = m02 * m11 * m30 - m01 * m12 * m30 - m02 * m10 * m31 + m00 * m12 * m31
                       + m01 * m10 * m32 - m00 * m11 * m32;

        Temp.m[3][3] = m01 * m12 * m20 - m02 * m11 * m20 + m02 * m10 * m21 - m00 * m12 * m21
                       - m01 * m10 * m22 + m00 * m11 * m22;

        *this = (T(1) / det) * Temp;
    }

    [[nodiscard]] Matrix4x4 GetInverse() const
    {
        Matrix4x4 Temp = *this;
        Temp.Inverse();
        return Temp;
    }

    void Scale(T s)
    {
        m[0][0] = s;
        m[0][1] = 0.0;
        m[0][2] = 0.0;
        m[0][3] = 0.0;
        m[1][0] = 0.0;
        m[1][1] = s;
        m[1][2] = 0.0;
        m[1][3] = 0.0;
        m[2][0] = 0.0;
        m[2][1] = 0.0;
        m[2][2] = s;
        m[2][3] = 0.0;
        m[3][0] = 0.0;
        m[3][1] = 0.0;
        m[3][2] = 0.0;
        m[3][3] = 1;
    }

    void Diagonal(T x, T y, T z, T w)
    {
        m[0][0] = x;
        m[0][1] = 0.0;
        m[0][2] = 0.0;
        m[0][3] = 0.0;
        m[1][0] = 0.0;
        m[1][1] = y;
        m[1][2] = 0.0;
        m[1][3] = 0.0;
        m[2][0] = 0.0;
        m[2][1] = 0.0;
        m[2][2] = z;
        m[2][3] = 0.0;
        m[3][0] = 0.0;
        m[3][1] = 0.0;
        m[3][2] = 0.0;
        m[3][3] = w;
    }

    void Rotate(T angle, Vec3<T> axis)
    {

        if (axis.LengthSquared() < epsilon_micro) {
            Identity();
        } else {
            axis.Normalize();

            T fCos         = (T)cos(angle);
            T fSin         = (T)sin(angle);
            T fOneMinusCos = 1.0f - fCos;
            T fX2          = axis.x * axis.x;
            T fY2          = axis.y * axis.y;
            T fZ2          = axis.z * axis.z;
            T fXYM         = axis.x * axis.y * fOneMinusCos;
            T fXZM         = axis.x * axis.z * fOneMinusCos;
            T fYZM         = axis.y * axis.z * fOneMinusCos;
            T fXSin        = axis.x * fSin;
            T fYSin        = axis.y * fSin;
            T fZSin        = axis.z * fSin;

            m[0][0] = fX2 * fOneMinusCos + fCos;
            m[0][1] = fXYM - fZSin;
            m[0][2] = fXZM + fYSin;
            m[0][3] = 0;

            m[1][0] = fXYM + fZSin;
            m[1][1] = fY2 * fOneMinusCos + fCos;
            m[1][2] = fYZM - fXSin;
            m[1][3] = 0;

            m[2][0] = fXZM - fYSin;
            m[2][1] = fYZM + fXSin;
            m[2][2] = fZ2 * fOneMinusCos + fCos;
            m[2][3] = 0;

            m[3][0] = 0;
            m[3][1] = 0;
            m[3][2] = 0;
            m[3][3] = 1;
        }
    }

    void LookAt(const Vec3<T> &eye, const Vec3<T> &at, const Vec3<T> &up)
    {

        Vec3<float> z_axis = at - eye;
        Vec3<float> x_axis = z_axis.CrossProduct(up);
        Vec3<float> y_axis = x_axis.CrossProduct(z_axis);

        x_axis.Normalize();
        y_axis.Normalize();
        z_axis.Normalize();

        Matrix4x4 Rot;
        Rot.m[0][0] = x_axis.x;
        Rot.m[0][1] = x_axis.y;
        Rot.m[0][2] = x_axis.z;
        Rot.m[0][3] = 0;

        Rot.m[1][0] = y_axis.x;
        Rot.m[1][1] = y_axis.y;
        Rot.m[1][2] = y_axis.z;
        Rot.m[1][3] = 0;

        Rot.m[2][0] = -z_axis.x;
        Rot.m[2][1] = -z_axis.y;
        Rot.m[2][2] = -z_axis.z;
        Rot.m[2][3] = 0;

        Rot.m[3][0] = 0.0f;
        Rot.m[3][1] = 0.0f;
        Rot.m[3][2] = 0.0f;
        Rot.m[3][3] = 1.0f;

        Matrix4x4 Trans;
        Trans.Translate(-eye.x, -eye.y, -eye.z);

        *this = Rot * Trans;
    }

    void Orthographic(T l, T r, T b, T t, T n, T f)
    {
        T sx = 1 / (r - l);
        T sy = 1 / (t - b);
        T sz = 1 / (f - n);

        m[0][0] = 2.0f * sx;
        m[0][1] = 0.0f;
        m[0][2] = 0.0f;
        m[0][3] = -(r + l) * sx;

        m[1][0] = 0.0f;
        m[1][1] = 2.0f * sy;
        m[1][2] = 0.0f;
        m[1][3] = -(t + b) * sy;

        m[2][0] = 0.0f;
        m[2][1] = 0.0f;
        m[2][2] = -2.0f * sz;
        m[2][3] = -(f + n) * sz;

        m[3][0] = 0.0f;
        m[3][1] = 0.0f;
        m[3][2] = 0.0f;
        m[3][3] = 1.0f;
    }

    void Perspective(T l, T r, T t, T b, T n, T f)
    {
        m[0][0] = 2.0f * n / (r - l);
        m[0][1] = 0.0f;
        m[0][2] = (r + l) / (r - l);
        m[0][3] = 0.0f;

        m[1][0] = 0.0f;
        m[1][1] = 2.0f * n / (t - b);
        m[1][2] = (t + b) / (t - b);
        m[1][3] = 0.0f;

        m[2][0] = 0.0f;
        m[2][1] = 0.0f;
        m[2][2] = -(f + n) / (f - n);
        m[2][3] = -2.0f * f * n / (f - n);

        m[3][0] = 0.0f;
        m[3][1] = 0.0f;
        m[3][2] = -1.0f;
        m[3][3] = 0.0f;
    }

    void PerspectiveInverse(T l, T r, T t, T b, T n, T f)
    {
        m[0][0] = (r - l) / (2.0f * n);
        m[0][1] = 0;
        m[0][2] = 0;
        m[0][3] = (r + l) / (2.0f * n);

        m[1][0] = 0;
        m[1][1] = (t - b) / (2.0f * n);
        m[1][2] = (t + b) / (2.0f * n);
        m[1][3] = 0;

        m[2][0] = 0;
        m[2][1] = 0;
        m[2][2] = 0;
        m[2][3] = -1;

        m[3][0] = 0;
        m[3][1] = 0;
        m[3][2] = -(f - n) / (2.0f * f * n);
        m[3][3] = (f + n) / (2.0f * f * n);
    }

    void Perspective(T FoV, T AspectRatio, T NearPlane, T FarPlane)
    {
        const T t = tan(FoV * 0.5f) * NearPlane;
        const T b = -t;

        const T l = AspectRatio * b;
        const T r = AspectRatio * t;

        Perspective(l, r, t, b, NearPlane, FarPlane);
    }

    Matrix4x4 IDENTITY()
    {
        Matrix4x4 matrix;
        matrix.Identity();
        return matrix;
    }

    Matrix4x4 ZERO()
    {
        Matrix4x4 matrix;
        matrix.Zero();
        return matrix;
    }

    Matrix4x4 ROTATEX(T angle)
    {
        Matrix4x4 matrix;
        matrix.Rotate_x(angle);
        return matrix;
    }

    Matrix4x4 ROTATEY(T angle)
    {
        Matrix4x4 matrix;
        matrix.Rotate_y(angle);
        return matrix;
    }

    Matrix4x4 ROTATEZ(T angle)
    {
        Matrix4x4 matrix;
        matrix.Rotate_z(angle);
        return matrix;
    }

    Matrix4x4 TRANSLATE(T x, T y, T z)
    {
        Matrix4x4 matrix;
        matrix.Translate(x, y, z);
        return matrix;
    }

    Matrix4x4 SCALE(T x, T y, T z)
    {
        Matrix4x4 matrix;
        matrix.Scale(x, y, z);
        return matrix;
    }

    Matrix4x4 operator*(const T &lhs)
    {
        Matrix4x4 oM;

        oM.m[0][0] = m[0][0] * lhs;
        oM.m[0][1] = m[0][1] * lhs;
        oM.m[0][2] = m[0][2] * lhs;
        oM.m[0][3] = m[0][3] * lhs;
        oM.m[1][0] = m[1][0] * lhs;
        oM.m[1][1] = m[1][1] * lhs;
        oM.m[1][2] = m[1][2] * lhs;
        oM.m[1][3] = m[1][3] * lhs;
        oM.m[2][0] = m[2][0] * lhs;
        oM.m[2][1] = m[2][1] * lhs;
        oM.m[2][2] = m[2][2] * lhs;
        oM.m[2][3] = m[2][3] * lhs;
        oM.m[3][0] = m[3][0] * lhs;
        oM.m[3][1] = m[3][1] * lhs;
        oM.m[3][2] = m[3][2] * lhs;
        oM.m[3][3] = m[3][3] * lhs;

        return oM;
    }
};

using Matrix4 = Matrix4x4<float>;

}

#endif
