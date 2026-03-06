#include "rational.hh"

#include "logger.hh"

#define ABS(n) n < 0 ? -n : n

__int128 pgcd(__int128 n, __int128 d)
{
    if (n == 0 || d == 0)
    {
        return 1;
    }
    else if (d > n)
    {
        std::swap(n, d);
    }

    while (d != 0)
    {
        n %= d;
        std::swap(n, d);
    }

    return n;
}

Q::Q(__int128 n, __int128 d)
{
    __int128 p = pgcd(ABS(n), ABS(d));
    numerator_ = n / p;
    denominator_ = d / p;
}

Q Q::operator+(const Q &other) const
{
    __int128 p = pgcd(denominator_, other.denominator_);

    // divide before mult to avoid overflow
    __int128 new_d = (denominator_ / p) * other.denominator_;
    __int128 new_n = numerator_ * (other.denominator_ / p)
        + other.numerator_ * (denominator_ / p);

    return Q(new_n, new_d);
}

Q Q::operator-(const Q &other) const
{
    return *this + Q(-other.numerator_, other.denominator_);
}

bool Q::operator==(const Q &other) const
{
    return get_value() == other.get_value();
}
bool Q::operator!=(const Q &other) const
{
    return get_value() != other.get_value();
}
bool Q::operator>(const Q &other) const
{
    return get_value() > other.get_value();
}
bool Q::operator<(const Q &other) const
{
    return get_value() < other.get_value();
}
bool Q::operator>=(const Q &other) const
{
    return get_value() >= other.get_value();
}
bool Q::operator<=(const Q &other) const
{
    return get_value() <= other.get_value();
}

Q Q::operator*(const Q &other) const
{
    __int128 p1 = pgcd(ABS(numerator_), ABS(denominator_));
    __int128 p2 = pgcd(ABS(denominator_), ABS(numerator_));

    __int128 x = (numerator_ / p1) * (other.numerator_ / p1);
    __int128 y = (denominator_ / p2) * (other.denominator_ / p2);

    return Q(x, y);
}

Q Q::operator/(const Q &other) const
{
    return *this * Q(other.denominator_, other.numerator_);
}

Q Q::operator%(const Q &other) const
{
    return *this - other * (*this / other);
}

Q Q::operator*(__int128 scalar) const
{
    __int128 p = pgcd(ABS(denominator_), ABS(scalar));
    return Q((scalar / p) * numerator_, denominator_ / p);
}

Q operator*(__int128 scalar, const Q &q)
{
    __int128 p = pgcd(ABS(q.denominator_), ABS(scalar));
    return Q((scalar / p) * q.numerator_, q.denominator_ / p);
}

std::ostream &Q::operator<<(std::ostream &os) const
{
    os << static_cast<long long>(numerator_) << " / "
       << static_cast<long long>(denominator_);
    return os;
}

std::ostream &operator<<(std::ostream &os, const Q &q)
{
    os << static_cast<long long>(q.numerator_) << " / "
       << static_cast<long long>(q.denominator_);
    return os;
}

Q Q::operator+(__int128 scalar) const
{
    return Q(numerator_ + scalar * denominator_, denominator_);
}

Q operator+(__int128 scalar, const Q &q)
{
    return Q(q.numerator_ + scalar * q.denominator_, q.denominator_);
}

Q Q::operator-(__int128 scalar) const
{
    return Q(numerator_ - scalar * denominator_, denominator_);
}

Q operator-(__int128 scalar, const Q &q)
{
    return Q(scalar * q.denominator_ - q.numerator_, q.denominator_);
}

Q Q::sin(int steps) const
{
    Q x = *this;
    Q result = x;
    Q term = x;
    Q x2 = x * x;

    for (int i = 1; i < steps; ++i)
    {
        // Formule : term_i+1 = term_i * (-x^2) / ((2i)*(2i+1))
        // On multiplie par x^2, on divise par les nouveaux facteurs, puis on
        // inverse le signe
        term = term * x2;
        term = term / (2 * i);
        term = term / (2 * i + 1);

        if (i % 2 == 1)
        {
            result = result - term;
        }
        else
        {
            result = result + term;
        }
    }
    return result;
}

Q Q::cos(int steps) const
{
    Q x = *this;
    Q result(1);
    Q term(1);
    Q x2 = x * x;

    for (int i = 1; i < steps; ++i)
    {
        // Formule : term_i+1 = term_i * (-x^2) / ((2i-1)*(2i))
        term = term * x2;
        term = term / (2 * i - 1);
        term = term / (2 * i);

        if (i % 2 == 1)
        {
            result = result - term;
        }
        else
        {
            result = result + term;
        }
    }
    return result;
}
