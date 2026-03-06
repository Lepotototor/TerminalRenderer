#include "point.hh"

template <>
Point2D<Q>::Point2D(__int128 x, __int128 y)
    : x_(Q(x))
    , y_(Q(y))
{}

template <>
Point3D<Q>::Point3D(__int128 x, __int128 y, __int128 z)
    : x_(Q(x))
    , y_(Q(y))
    , z_(Q(z))
{}
