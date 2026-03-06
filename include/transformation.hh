#pragma once

#include "point.hh"

class Coordinates
{
public:
    ~Coordinates() = default;

    static Coordinates &instance();

    Q dx = 0;
    Q dy = 0;
    Q dz = 1;

    Q angle_xz = 0;
    Q angle_xy = 0;
    Q angle_yz = 0;

private:
    Coordinates() = default;
};

template <typename T>
Point2D<T> point_to_screen(const Point2D<T> &p);

template <typename T>
Point2D<T> project(const Point3D<T> &p);

Point3D<double> rotate_xz(const Point3D<double> &p, const Q &angle);
Point3D<double> rotate_xy(const Point3D<double> &p, const Q &angle);
Point3D<double> rotate_yz(const Point3D<double> &p, const Q &angle);

Point3D<double> rotate(const Point3D<Q> &p);
// Point3D<T> rotate_xz(const Point3D<T> &p, const Q &angle);

#include "transformation.hxx"
