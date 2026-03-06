#include "shape.hh"

#include <fstream>
#include <iostream>
#include <sstream>

#include "camera.hh"
#include "screen.hh"
#include "transformation.hh"

#define FACTOR 1000000

void Shape::draw_faces()
{
    // const Camera &camera = Camera::instance();
    for (const std::vector<unsigned> &face : faces)
    {
        for (unsigned i = 0; i < face.size(); i++)
        {
            const Point3D<Q> a = vertices[face[i]];
            const Point3D<Q> b = vertices[face[(i + 1) % face.size()]];

            const Point2D<double> &p1 = point_to_screen(project(rotate(a)));
            const Point2D<double> &p2 = point_to_screen(project(rotate(b)));

            Screen::instance().draw_line(p1, p2);
        }
    }
}

std::vector<std::string> split(const std::string &str, char c = ' ')
{
    std::vector<std::string> res;
    std::stringstream ss{ str };

    for (std::string word; getline(ss, word, c);)
    {
        res.push_back(word);
    }

    return res;
}

Shape Shape::parse_obj(const std::string &filename)
{
    std::ifstream is{ filename };
    if (!is.good())
    {
        std::cerr << "File \'" << filename << "\' not found" << std::endl;
        throw std::invalid_argument("Invalid file");
    }

    std::vector<Point3D<Q>> vertices;
    std::vector<std::vector<unsigned>> faces;

    for (std::string line; std::getline(is, line);)
    {
        std::vector<std::string> words = split(line);

        if (words[0] == "v")
        {
            Q x = Q(stod(words[1]) * FACTOR, FACTOR);
            Q y = Q(stod(words[2]) * FACTOR, FACTOR);
            Q z = Q(stod(words[3]) * FACTOR, FACTOR);

            vertices.push_back(Point3D<Q>{ x, y, z });
        }
        else if (words[0] == "f")
        {
            std::vector<unsigned> indexes;

            for (unsigned i = 1; i < words.size(); i++)
            {
                indexes.push_back(stoi(split(words[i], '/')[0]) - 1);
            }

            faces.push_back(indexes);
        }
    }

    return Shape{ vertices, faces };
}

const Q quart = Q(1, 4);
const Q m_quart = -1 * quart;
const std::vector<Point3D<Q>> square_v = {
    { quart, quart, quart },       { m_quart, quart, quart },
    { m_quart, m_quart, quart },   { quart, m_quart, quart },

    { quart, quart, m_quart },     { m_quart, quart, m_quart },
    { m_quart, m_quart, m_quart }, { quart, m_quart, m_quart },
};

const std::vector<std::vector<unsigned>> square_f = {
    { 0, 1, 2, 3 }, { 4, 5, 6, 7 }, { 0, 4 }, { 1, 5 }, { 2, 6 }, { 3, 7 },

};

const Q sp = Q(3, 10);
const Q m_sp = Q(-3, 10);
const Q t = Q(4, 10);

const std::vector<Point3D<Q>> pyramid_vertices = { { m_sp, m_sp, m_sp },
                                                   { sp, m_sp, m_sp },
                                                   { sp, m_sp, sp },
                                                   { m_sp, m_sp, sp },
                                                   { 0, t, 0 } };

const std::vector<std::vector<unsigned>> pyramid_faces = { { 0, 1, 2, 3 },
                                                           { 0, 1, 4 },
                                                           { 1, 2, 4 },
                                                           { 2, 3, 4 },
                                                           { 3, 0, 4 } };

const Q so = Q(4, 10);
const Q m_so = Q(-4, 10);

const std::vector<Point3D<Q>> octo_vertices = { { so, 0, 0 }, { m_so, 0, 0 },
                                                { 0, so, 0 }, { 0, m_so, 0 },
                                                { 0, 0, so }, { 0, 0, m_so } };

const std::vector<std::vector<unsigned>> octo_faces = {
    { 2, 0, 4 }, { 2, 4, 1 }, { 2, 1, 5 }, { 2, 5, 0 },
    { 3, 0, 4 }, { 3, 4, 1 }, { 3, 1, 5 }, { 3, 5, 0 }
};

const Q st = Q(4, 10);
const Q m_st = Q(-4, 10);

const std::vector<Point3D<Q>> tetra_vertices = { { st, st, st },
                                                 { m_st, m_st, st },
                                                 { m_st, st, m_st },
                                                 { st, m_st, m_st } };

const std::vector<std::vector<unsigned>> tetra_faces = { { 0, 1, 2 },
                                                         { 0, 1, 3 },
                                                         { 0, 2, 3 },
                                                         { 1, 2, 3 } };

const Q wh = Q(3, 10);
const Q m_wh = Q(-3, 10);
const Q len = Q(1, 2);
const Q m_len = Q(-1, 2);

const std::vector<Point3D<Q>> prism_vertices = {
    { 0, wh, len },   { m_wh, m_wh, len },   { wh, m_wh, len },

    { 0, wh, m_len }, { m_wh, m_wh, m_len }, { wh, m_wh, m_len }
};

const std::vector<std::vector<unsigned>> prism_faces = { { 0, 1, 2 },
                                                         { 3, 4, 5 },
                                                         { 0, 1, 4, 3 },
                                                         { 0, 2, 5, 3 },
                                                         { 1, 2, 5, 4 } };

const Q radius = Q(4, 10);
const Q m_radius = Q(-4, 10);
const Q height = Q(3, 5);
const Q m_height = Q(-3, 5);
const Q sqrt_3_div_2 = Q(86602540378, 100000000000);

const std::vector<Point3D<Q>> diamond_vertices = {
    { 0, height, 0 },
    { 0, m_height, 0 },

    { radius, 0, 0 },
    { radius / 2, 0, radius *sqrt_3_div_2 },
    { m_radius / 2, 0, radius *sqrt_3_div_2 },
    { m_radius, 0, 0 },
    { m_radius / 2, 0, m_radius *sqrt_3_div_2 },
    { radius / 2, 0, m_radius *sqrt_3_div_2 }
};

const std::vector<std::vector<unsigned>> diamond_faces = {
    { 0, 2, 3 }, { 0, 3, 4 }, { 0, 4, 5 },
    { 0, 5, 6 }, { 0, 6, 7 }, { 0, 7, 2 },

    { 1, 2, 3 }, { 1, 3, 4 }, { 1, 4, 5 },
    { 1, 5, 6 }, { 1, 6, 7 }, { 1, 7, 2 }
};

Shape Shape::get_shape(char **argv)
{
    std::string name = argv[1] == nullptr ? "" : argv[1];

    if (name == "--parse")
    {
        return parse_obj(argv[2]);
    }
    else if (name == "pyramid")
    {
        return Shape{ pyramid_vertices, pyramid_faces };
    }
    else if (name == "prism")
    {
        return Shape{ prism_vertices, prism_faces };
    }
    else if (name == "octo")
    {
        return Shape{ octo_vertices, octo_faces };
    }
    else if (name == "tetra")
    {
        return Shape{ tetra_vertices, tetra_faces };
    }
    else if (name == "diamond")
    {
        return Shape{ diamond_vertices, diamond_faces };
    }
    else
    {
        return Shape{ square_v, square_f };
    }
}
