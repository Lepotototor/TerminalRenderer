#pragma once

#include <cmath>

#include "logger.hh"
#include "screen.hh"
#include "transformation.hh"

template <typename T>
Point2D<T> point_to_screen(const Point2D<T> &p)
{
    const T new_x = ((p.x() + 1) / 2) * Screen::instance().width();
    const T new_y = (1 - (p.y() + 1) / 2) * Screen::instance().height();

    return Point2D<T>(new_x, new_y);
}

template <typename T>
Point2D<T> project(const Point3D<T> &p)
{
    const T x = p.x() / p.z();
    const T y = p.y() / p.z();

    return Point2D<T>(x, y);
}
