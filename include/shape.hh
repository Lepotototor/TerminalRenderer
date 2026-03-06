#pragma once

#include <vector>

#include "point.hh"

struct Shape
{
    Shape(const std::vector<Point3D<Q>> &v,
          const std::vector<std::vector<unsigned>> &f)
        : vertices(v)
        , faces(f)
    {}

    std::vector<Point3D<Q>> vertices;
    std::vector<std::vector<unsigned>> faces;

    void draw_faces();

    static Shape get_shape(char **argv);

    static Shape parse_obj(const std::string &filename);
};

// Available:
// - square
// - pyramid
// - prism
// - octo
// - tetra
// - diamond
