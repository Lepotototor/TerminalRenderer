#include "screen.hh"

#include <iostream>
#include <sys/ioctl.h>
#include <termios.h>

#include "logger.hh"

Screen::Screen()
{
    set_size();

    // Remove echo and canonical mode of the terminal
    struct termios raw;
    tcgetattr(0, &raw);
    raw.c_lflag &= ~(ECHO | ICANON);
    tcsetattr(0, TCSAFLUSH, &raw);

    // Enter Alternate screen
    // std::cout << "\033[?1049h";

    // Hide cursor
    std::cout << "\033[?25l";

    info("Init Screen");
}

Screen::~Screen()
{
    // Exit Alternate screen
    std::cout << "\033[?1049l";

    // Reset Colors
    std::cout << "\x1b[0m";

    delete[] intern_buffer_;
    delete[] user_buffer_;

    info("Destroy Screen");
}

Screen &Screen::instance()
{
    static Screen instance_;
    return instance_;
}

std::string Screen::set_fore(const color &color)
{
    std::string seq = "[38;2;";
    seq += std::to_string(color.r) + ";";
    seq += std::to_string(color.g) + ";";
    seq += std::to_string(color.b) + ";";
    seq += "m";

    return "\x1b" + seq;
}

std::string Screen::set_back(const color &color)
{
    std::string seq = "[48;2;";
    seq += std::to_string(color.r) + ";";
    seq += std::to_string(color.g) + ";";
    seq += std::to_string(color.b) + ";";
    seq += "m";

    return "\x1b" + seq;
}

void Screen::set_size()
{
    struct winsize window;
    if (ioctl(1, TIOCGWINSZ, &window) == -1)
    {
        throw std::runtime_error("Can't get window size");
    }

    width_ = window.ws_col;
    height_ = window.ws_row * 2;
    size_ = width_ * height_;

    info("SCREEN INFO:  w: " + std::to_string(width_) + " h: "
         + std::to_string(height_) + "  size: " + std::to_string(size_));

    delete[] intern_buffer_;
    delete[] user_buffer_;
    intern_buffer_ = new color[size_];
    user_buffer_ = new color[size_];
}

void Screen::render()
{
    // Swap the buffers
    color *tmp = user_buffer_;
    user_buffer_ = intern_buffer_;
    intern_buffer_ = tmp;

    std::string content = "";

    for (int i = 0; i < height_; i += 2)
    {
        for (int j = 0; j < width_; j++)
        {
            const color &f = intern_buffer_[i * width_ + j];
            const color &b = intern_buffer_[(i + 1) * width_ + j];

            const std::string &back = set_back(b);
            const std::string &fore = set_fore(f);

            content += back + fore + "\u2580";
        }
    }

    std::cout << content << std::flush;
}

void Screen::clear(const color &c)
{
    for (unsigned i = 0; i < size_; i++)
    {
        user_buffer_[i] = c;
    }
}

void Screen::draw_point(const Point2D<Q> &p)
{
    int x = p.x().get_value();
    int y = p.y().get_value();

    if (x < 0 || y < 0 || x >= width_ || y >= height_)
    {
        return;
    }

    // color back{ 1, 25, 54 };
    color fore{ 236, 5, 142 };

    user_buffer_[y * width_ + x] = fore;
}

void Screen::draw_point(const Point2D<double> &p)
{
    int x = p.x();
    int y = p.y();

    if (x < 0 || y < 0 || x >= width_ || y >= height_)
    {
        return;
    }

    // color back{ 1, 25, 54 };
    color fore{ 236, 5, 142 };

    user_buffer_[y * width_ + x] = fore;
}

// Bresenham algorithm
void Screen::draw_line(const Point2D<int> &start, const Point2D<int> &end)
{
    color fore{ 236, 5, 142 };

    int x0 = start.x();
    int y0 = start.y();
    int x1 = end.x();
    int y1 = end.y();

    int dx = std::abs(x1 - x0);
    int dy = -std::abs(y1 - y0);
    int sx = (x0 < x1) ? 1 : -1;
    int sy = (y0 < y1) ? 1 : -1;

    int err = dx + dy;

    while (true)
    {
        if (x0 >= 0 && x0 < width_ && y0 >= 0 && y0 < height_)
        {
            user_buffer_[y0 * width_ + x0] = fore;
        }

        if (x0 == x1 && y0 == y1)
            break;

        int e2 = 2 * err;

        if (e2 >= dy)
        {
            err += dy;
            x0 += sx;
        }
        if (e2 <= dx)
        {
            err += dx;
            y0 += sy;
        }
    }
}

void Screen::draw_line(const Point2D<double> &start, const Point2D<double> &end)
{
    Point2D<int> s{ int(start.x()), int(start.y()) };
    Point2D<int> e{ int(end.x()), int(end.y()) };
    draw_line(s, e);
}

void Screen::draw_line(const Point2D<Q> &start, const Point2D<Q> &end)
{
    Point2D<int> s{ int(start.x().get_value()), int(start.y().get_value()) };
    Point2D<int> e{ int(end.x().get_value()), int(end.y().get_value()) };
    draw_line(s, e);
}
