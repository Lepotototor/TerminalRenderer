#pragma once

#include "point.hh"

template <typename T>
std::ostream &operator<<(std::ostream &os, const Point2D<T> &p)
{
    os << "(" << p.x() << ", " << p.y() << ")";
    return os;
}

template <typename T>
std::ostream &Point2D<T>::operator<<(std::ostream &os) const
{
    os << "(" << x_ << ", " << y_ << ")";
    return os;
}

template <typename T>
std::ostream &operator<<(std::ostream &os, const Point3D<T> &p)
{
    os << "(" << p.x() << ", " << p.y() << ", " << p.z() << ")";
    return os;
}

template <typename T>
std::ostream &Point3D<T>::operator<<(std::ostream &os) const
{
    os << "(" << x_ << ", " << y_ << ", " << z_ << ")";
    return os;
}
