

#ifndef NUX_ALGO_H
#define NUX_ALGO_H

#include "../NuxCore.h"
#include "MathUtility.h"
#include "Point.h"

namespace nux
{

inline int PointInside2DPolygon(Point2D<float> *polygon, int n, Point2D<float> pt,
                                const int onedge)
{
    nuxAssert(n > 3);
    if (n < 3)
        return 0;

    int __count = 0;

    Point2D<float> p1, p2;

    p1 = polygon[0];

    for (int i = 1; i <= n; ++i) {

        if (pt == p1)
            return onedge;

        p2 = polygon[i % n];

        if (pt.y < nux::Min<float>(p1.y, p2.y) || pt.y > nux::Max<float>(p1.y, p2.y)) {

            p1 = p2;
            continue;
        }

        if (pt.y > nux::Min<float>(p1.y, p2.y) && pt.y < nux::Max<float>(p1.y, p2.y)) {

            if (pt.x <= nux::Max<float>(p1.x, p2.x)) {

                if (p1.y == p2.y && pt.x >= nux::Min<float>(p1.x, p2.x))
                    return onedge;

                if (p1.x == p2.x) {

                    if (p1.x == pt.x)
                        return onedge;

                    else
                        ++__count;
                }

                else {

                    double xinters = (pt.y - p1.y) * (p2.x - p1.x) / (p2.y - p1.y) + p1.x;

                    if (nux::Abs(pt.x - xinters) < dbl_epsilon)
                        return onedge;

                    if (pt.x < xinters)
                        ++__count;
                }
            }
        }

        else {

            if (pt.y == p2.y && pt.x <= p2.x) {

                const Point2D<float> &p3 = polygon[(i + 1) % n];

                if (pt.y >= nux::Min<float>(p1.y, p3.y) && pt.y <= nux::Max<float>(p1.y, p3.y)) {
                    ++__count;
                } else {
                    __count += 2;
                }
            }
        }

        p1 = p2;
    }

    if (__count % 2 == 0)
        return (0);

    else
        return (1);
}
}

#endif
