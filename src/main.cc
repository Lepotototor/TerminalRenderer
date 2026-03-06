#include <unistd.h>

#include "camera.hh"
#include "shape.hh"
#include "signal_handling.hh"
#include "transformation.hh"

#define FPS 60
#define DT Q(1, FPS)
#define Q_PI Q(355, 113)

int main(int argc, char **argv)
{
    init_handler();

    color back{ 1, 25, 54 };
    Screen::instance().clear(back);

    int i = 0;

    Shape shape = Shape::get_shape(argv);

    Camera camera = Camera::instance();

    Coordinates &coor = Coordinates::instance();

    for (size_t c = 1;; c++)
    {
        if (c % 10000 == 0)
        {
            coor.angle_xz = coor.angle_xz + Q_PI * DT;

            Screen::instance().clear(back);

            shape.draw_faces();
            // const Point2D<Q> &p =
            //     point_to_screen(project(camera.translate({ 0, 0, 1 })));
            // Screen::instance().draw_point(p);

            Screen::instance().render();

            c = 1;
            i++;
        }
    }

    return 0;
}
