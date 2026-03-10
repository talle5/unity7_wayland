

#include "../NuxCore.h"
#include "Bezier.h"
#include "MathFunctions.h"

namespace nux
{

double *Bernstein(int n, double t)
{
    if (n < 0) {
        std::abort();
    }

    double *bernstein;
    int i;

    bernstein = new double[n + 1];

    for (i = 0; i <= n; i++) {
        bernstein[i] = BinomialCoefficient(n, i) * PowerInt<double>(t, i)
                       * PowerInt<double>(1.0 - t, n - i);
    }

    return bernstein;
}

void Bezier_XY(int n, double t, double xcon[], double ycon[], double *xval, double *yval)
{
    if (n < 0) {
        std::abort();
    }

    double *bval;
    int i;

    bval = Bernstein(n, t);

    *xval = 0.0;

    for (i = 0; i <= n; i++)
        *xval = *xval + xcon[i] * bval[i];

    *yval = 0.0;

    for (i = 0; i <= n; i++)
        *yval = *yval + ycon[i] * bval[i];

    delete[] bval;
}

void Bezier_XYZ(int n, double t, double xcon[], double ycon[], double zcon[], double *xval,
                double *yval, double *zval)
{
    if (n < 0)
        std::abort();

    double *bval;
    int i;

    bval = Bernstein(n, t);

    *xval = 0.0;

    for (i = 0; i <= n; i++)
        *xval = *xval + xcon[i] * bval[i];

    *yval = 0.0;

    for (i = 0; i <= n; i++)
        *yval = *yval + ycon[i] * bval[i];

    *zval = 0.0;

    for (i = 0; i <= n; i++)
        *zval = *zval + zcon[i] * bval[i];

    delete[] bval;
}

}
