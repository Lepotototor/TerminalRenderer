#include "transformation.hh"

#define FPS 60
#define DT Q(1, FPS)
#define Q_PI Q(355, 113)

Coordinates &Coordinates::instance()
{
    static Coordinates instance_;
    return instance_;
}

Point3D<double> rotate_xz(const Point3D<double> &p, const Q &angle)
{
    double s = std::sin(angle.get_value());
    double c = std::cos(angle.get_value());

    double x = p.x() * c - p.z() * s;
    double z = p.x() * s + p.z() * c;

    Point3D res{ x, p.y(), z };
    return res;
}

Point3D<double> rotate_xy(const Point3D<double> &p, const Q &angle)
{
    double s = std::sin(angle.get_value());
    double c = std::cos(angle.get_value());

    double x = p.x() * c - p.y() * s;
    double y = p.x() * s + p.y() * c;

    return Point3D(x, y, p.z());
}

Point3D<double> rotate(const Point3D<Q> &p)
{
    Coordinates &coor = Coordinates::instance();

    Point3D<double> np{ p.x().get_value(), p.y().get_value(),
                        p.z().get_value() };

    np = rotate_xz(np, coor.angle_xz);
    // np = rotate_xy(np, coor.angle_xy);

    Point3D<double> res = Point3D<double>(np.x() + coor.dx.get_value(),
                                          np.y() + coor.dy.get_value(),
                                          np.z() + coor.dz.get_value());

    return res;
}
