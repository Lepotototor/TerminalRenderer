#include "camera.hh"

#include <cmath>

#include "transformation.hh"

Camera &Camera::instance()
{
    static Camera instance_;
    return instance_;
}

Point3D<double> Camera::forward() const
{
    double cp = std::cos(pitch_.get_value());
    double sp = std::sin(pitch_.get_value());

    double cy = std::cos(yaw_.get_value());
    double sy = std::sin(yaw_.get_value());

    return { cp * cy, sp, cp * sy };
}

Point3D<double> Camera::translate(const Point3D<Q> &p) const
{
    // std::cout << "CP: " << position_ << std::endl;
    // std::cout << "Point: " << p << std::endl;

    Q x = p.x() - position_.x();
    Q y = p.y() - position_.y();
    Q z = p.z() - position_.z();

    Point3D<double> res{ x.get_value(), y.get_value(), z.get_value() };

    // std::cout << "Res: " << Point3D{ x, y, z } << std::endl;

    // res = rotate_xy(res, yaw_);

    return res;
}
