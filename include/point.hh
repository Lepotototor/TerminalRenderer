#pragma once

#include <iostream>

#include "rational.hh"

template <typename T>
struct Point2D
{
public:
    Point2D(__int128 x, __int128 y);

    Point2D(const T &x, const T &y)
        : x_(x)
        , y_(y)
    {}

    Point2D(const Point2D &) = default;
    Point2D(Point2D &&) = default;
    Point2D &operator=(const Point2D &) = default;
    Point2D &operator=(Point2D &&) = default;

    inline const T &x() const
    {
        return x_;
    }
    inline const T &y() const
    {
        return y_;
    }

    std::ostream &operator<<(std::ostream &os) const;

private:
    T x_;
    T y_;
};

template <typename T>
struct Point3D
{
public:
    Point3D(const T &x, const T &y, const T &z)
        : x_(x)
        , y_(y)
        , z_(z)
    {}

    Point3D(__int128 x, __int128 y, __int128 z);

    Point3D(const Point3D &) = default;
    Point3D(Point3D &&) = default;
    Point3D &operator=(const Point3D &) = default;
    Point3D &operator=(Point3D &&) = default;

    inline const T &x() const
    {
        return x_;
    }
    inline const T &y() const
    {
        return y_;
    }
    inline const T &z() const
    {
        return z_;
    }

    std::ostream &operator<<(std::ostream &os) const;

private:
    T x_;
    T y_;
    T z_;
};

#include "point.hxx"
