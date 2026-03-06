#pragma once

#include "point.hh"

#define Q_PI Q(355, 113)

class Camera
{
private:
    Camera() = default;

    Point3D<Q> position_ = { 0, 0, 0 };
    Q pitch_ = 0;
    Q yaw_ = 0;

public:
    ~Camera() = default;

    static Camera &instance();

    Point3D<double> forward() const;
    Point3D<double> translate(const Point3D<Q> &p) const;
};
