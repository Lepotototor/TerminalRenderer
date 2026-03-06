#pragma once

#include <iostream>

class Q
{
private:
    __int128 numerator_;
    __int128 denominator_;

public:
    Q(__int128 n)
        : numerator_(n)
        , denominator_(1)
    {}

    Q(__int128 n, __int128 d);

    Q(const Q &) = default;
    Q(Q &&) = default;
    Q &operator=(const Q &) = default;
    Q &operator=(Q &&) = default;

    inline int numerator() const
    {
        return numerator_;
    }
    inline int denominator() const
    {
        return denominator_;
    }
    inline double get_value() const
    {
        return double(numerator_) / double(denominator_);
    }

    std::ostream &operator<<(std::ostream &os) const;
    friend std::ostream &operator<<(std::ostream &os, const Q &q);

    Q operator+(const Q &other) const;
    Q operator-(const Q &other) const;
    Q operator*(const Q &other) const;
    Q operator/(const Q &other) const;
    Q operator%(const Q &other) const;

    bool operator==(const Q &other) const;
    bool operator!=(const Q &other) const;
    bool operator>(const Q &other) const;
    bool operator<(const Q &other) const;
    bool operator>=(const Q &other) const;
    bool operator<=(const Q &other) const;

    Q operator*(__int128 scalar) const;
    friend Q operator*(__int128 scalar, const Q &q);

    Q operator+(__int128 scalar) const;
    friend Q operator+(__int128 scalar, const Q &q);

    Q operator-(__int128 scalar) const;
    friend Q operator-(__int128 scalar, const Q &q);

    Q sin(int steps = 2) const;
    Q cos(int steps = 2) const;
};
