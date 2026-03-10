#ifndef POINT2D_INL_H
#define POINT2D_INL_H

namespace nux
{
template <typename T> class Point2D
{
    public:
    Point2D();
    Point2D(T const &x, T const &y);

    T x, y;
};

template <typename T> bool operator==(const Point2D<T> &lhs, const Point2D<T> &rhs);

template <typename T> bool operator!=(const Point2D<T> &lhs, const Point2D<T> &rhs);


using Point2 = Point2D<float>;

template <typename T> Point2D<T>::Point2D() : x(0), y(0) {}

template <typename T> Point2D<T>::Point2D(T const &X, T const &Y) : x(X), y(Y) {}

template <typename T> bool operator==(const Point2D<T> &lhs, const Point2D<T> &rhs)
{ return (lhs.x == rhs.x) && (lhs.y == rhs.y); }

template <typename T> bool operator!=(const Point2D<T> &lhs, const Point2D<T> &rhs)
{ return !(lhs == rhs); }

template <typename T> Point2D<T> operator-(const Point2D<T> &lhs, const Point2D<T> &rhs)
{ return Point2D<T>(lhs.x - rhs.x, lhs.y - rhs.y); }

template <typename T> Point2D<T> operator+(const Point2D<T> &lhs, const Point2D<T> &rhs)
{ return Point2D<T>(lhs.x + rhs.x, lhs.y + rhs.y); }

template <typename T, typename S> Point2D<T> operator*(const Point2D<T> &lhs, S rhs)
{ return Point2D<T>(lhs.x * rhs, lhs.y * rhs); }

template <typename T, typename S> Point2D<T> operator*(S lhs, const Point2D<T> &rhs)
{ return Point2D<T>(rhs.x * lhs, rhs.y * lhs); }


template<typename T>
  class Point3D
  {
  public:
    Point3D();
    ~Point3D();
    Point3D (const Point3D &Pt);
    Point3D (T x, T y, T z);

    void Set (T X, T Y, T Z);
    bool operator == (const Point3D<T>& Pt) const;
    bool operator != (const Point3D<T>& Pt) const;

    T x, y, z;
  };

  template<typename T>
  Point3D<T>::Point3D()
  {
    x = 0;
    y = 0;
    z = 0;
  }

  template<typename T>
  Point3D<T>::~Point3D()
  = default;

  template<typename T>
  Point3D<T>::Point3D (const Point3D &Pt)
  {
    x = Pt.x;
    y = Pt.y;
    z = Pt.z;
  }

  template<typename T>
  Point3D<T>::Point3D (T X, T Y, T Z)
  {
    x = X;
    y = Y;
    z = Z;
  }

  template<typename T>
  void Point3D<T>::Set (T X, T Y, T Z)
  {
    x = X;
    y = Y;
    z = Z;
  }

  template<typename T>
  bool Point3D<T>::operator == (const Point3D<T>& Pt) const
  {
    if ( (x == Pt.x) &&
         (y == Pt.y) &&
         (z == Pt.z) )
    {
      return true;
    }

    return false;
  }

  template<typename T>
  bool Point3D<T>::operator != (const Point3D<T>& Pt) const
  {
    return ! ( (*this) == Pt);
  }

  using Point3 = Point3D<float>;

}

#endif
