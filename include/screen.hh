#pragma once

#include "point.hh"

struct color
{
    unsigned char r;
    unsigned char g;
    unsigned char b;
};

// Singleton class using to manipulate terminal screen
class Screen
{
public:
    ~Screen();

    static Screen &instance();

    inline int width()
    {
        return width_;
    }
    inline int height()
    {
        return height_;
    }
    inline unsigned size()
    {
        return size_;
    }

    inline color *get_buffer()
    {
        return user_buffer_;
    }

    void draw_point(const Point2D<Q> &p);
    void draw_point(const Point2D<double> &p);

    void draw_line(const Point2D<int> &start, const Point2D<int> &end);
    void draw_line(const Point2D<double> &start, const Point2D<double> &end);
    void draw_line(const Point2D<Q> &start, const Point2D<Q> &end);

    void set_size();

    void render();
    void clear(const color &);

private:
    Screen();

    std::string set_fore(const color &color);
    std::string set_back(const color &color);

    int width_ = 0;
    int height_ = 0;
    unsigned size_ = 0;

    color *intern_buffer_ = nullptr;
    color *user_buffer_ = nullptr;
};
