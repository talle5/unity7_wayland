

#ifndef SPLINE_H
#define SPLINE_H

#include <vector>

namespace nux {

double *d3_np_fs(int n, double a[], double b[]);
double *spline_cubic_set(int n, double t[], double y[], int ibcbeg,
                         double ybcbeg, int ibcend, double ybcend);
double spline_cubic_val(int n, double t[], double tval, double y[],
                        double ypp[], double *ypval, double *yppval);

class CubicSpline {
public:
  CubicSpline();
  CubicSpline(const CubicSpline &Other);
  CubicSpline &operator=(const CubicSpline &Other);

  CubicSpline(int numpoint, std::vector<double> x_array,
              std::vector<double> y_array, int ibcbeg = 0, double ybcbeg = 0,
              int ibcend = 0, double ybcend = 0);
  void Set(int numpoint, std::vector<double> x_array,
           std::vector<double> y_array, int ibcbeg = 0, double ybcbeg = 0,
           int ibcend = 0, double ybcend = 0);

  ~CubicSpline();






































































































  double *Compute(int ibcbeg, double ybcbeg, int ibcend, double ybcend);


























































  double Eval(double tval);









































  double *SolveTridiag(int n, double a[], double b[]);

public:
  double *t;
  double *y;
  double *ddy;

  int ibcbeg_;
  double ybcbeg_;
  int ibcend_;
  double ybcend_;

  int np;
};

}

#endif
