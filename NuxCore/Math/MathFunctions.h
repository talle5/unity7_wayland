

#ifndef MATHFUNCTIONS_H
#define MATHFUNCTIONS_H

#include <cmath>

namespace nux
{

int Factorial(int n);
double BinomialCoefficient(int n, int k);




template <class T> inline T PowerInt(T _X, int _Y)
{
    unsigned int _N;

    if (_Y >= 0)
        _N = _Y;
    else
        _N = -_Y;

    for (T _Z = T(1);; _X *= _X) {
        if ((_N & 1) != 0)
            _Z *= _X;

        if ((_N >>= 1) == 0)
            return (_Y < 0 ? T(1) / _Z : _Z);
    }
}

int Factorial(int n)
{
    int i = 1;

    while (0 < n) {
        i *= n;
        n--;
    }

    return i;
}

double BinomialCoefficient(int n, int k)
{
    if (n < 0)
        std::abort();

    if (k < 0 || k > n)
        return 0.0;

    double d = (double)Factorial(n) / (double)(Factorial(n - k) * Factorial(k));
    return d;
}

double Power(double x, double y) { return std::pow(x, y); }

double Log2(double d) { return std::log(d) / std::log(2.0); }

double Floor(double d) { return std::floor(d); }

}

#endif
