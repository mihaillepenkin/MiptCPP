#include <cassert>
#include <cmath>
#include <istream>
#include <numeric>
#include <ostream>
#include <sstream>
#include <vector>

template <typename D> class addable {
protected:
    D & derived() {
        return *static_cast<D *>(this);
    }
    D const & derived() const {
        return *static_cast<D const *>(this);
    }
public:
    friend auto operator+(D lhs, D const & rhs) {
        return lhs += rhs;
    }
};

template <typename D> class subtractable {
protected:
    D & derived() {
        return *static_cast<D *>(this);
    }
    D const & derived() const {
        return *static_cast<D const *>(this);
    }
public:
    friend auto operator-(D lhs, D const & rhs) {
        return lhs -= rhs;
    }
};

template <typename D> class multipliable {
protected:
    D & derived() {
        return *static_cast<D *>(this);
    }
    D const & derived() const {
        return *static_cast<D const *>(this);
    }
public:
    friend auto operator*(D lhs, D const & rhs) {
        return lhs *= rhs;
    }
};

template <typename D> class dividable {
protected:
    D & derived() {
        return *static_cast<D *>(this);
    }
    D const & derived() const {
        return *static_cast<D const *>(this);
    }
public:
    friend auto operator/(D lhs, D const & rhs) {
        return lhs /= rhs;
    }
};

template <typename D> class incrementable {
protected:
    D & derived() {
        return *static_cast<D *>(this);
    }
    D const & derived() const {
        return *static_cast<D const *>(this);
    }
public:
    D & operator++() {
        derived() += 1;
        return derived();
    }
};

template <typename D> class decrementable {
protected:
    D & derived() {
        return *static_cast<D *>(this);
    }
    D const & derived() const {
        return *static_cast<D const *>(this);
    }
public:
    D & operator--() {
        derived() -= 1;
        return derived();
    }
};

template <typename T> class Rational :
    public addable<Rational<T>>,
    public subtractable<Rational<T>>,
    public multipliable<Rational<T>>,
    public dividable<Rational<T>>,
    public incrementable<Rational<T>>,
    public decrementable<Rational<T>> {
public:
    using incrementable<Rational<T>>::operator++;
    using decrementable<Rational<T>>::operator--;

    Rational(T num = 0, T den = 1) : m_num(num), m_den(den) {
        reduce();
    }

    explicit operator double() const {
        return 1.0 * m_num / m_den;
    }

    auto & operator+=(Rational<T> const & other) {
        auto lcm = std::lcm(m_den, other.m_den);
        m_num = m_num * (lcm / m_den) + other.m_num * (lcm / other.m_den);
        m_den = lcm;
        reduce();
        return *this;
    }

    auto & operator-=(Rational<T> const & other) {
        return *this += Rational(other.m_num * -1, other.m_den);
    }

    auto & operator*=(Rational<T> const & other) {
        m_num *= other.m_num;
        m_den *= other.m_den;
        reduce();
        return *this;
    }

    auto & operator/=(Rational<T> const & other) {
        return *this *= Rational<T>(other.m_den, other.m_num);
    }

    auto operator++(int) & {
        auto x = *this;
        *this += 1;
        return x;
    }

    auto operator--(int) & {
        auto x = *this;
        *this -= 1;
        return x;
    }

    friend auto operator==(Rational<T> const & lhs, Rational<T> const & rhs) {
        int left = lhs.m_num * rhs.m_den;
        int right = rhs.m_num * lhs.m_den;
        return (left == right);
    }

    friend auto operator<=>(Rational<T> const & lhs, Rational<T> const & rhs) {
        int left = lhs.m_num * rhs.m_den;
        int right = rhs.m_num * lhs.m_den;
        return (left <=> right);
    }

    friend auto & operator>>(std::istream & stream, Rational<T> & rational) {
        return (stream >> rational.m_num).ignore() >> rational.m_den;
    }

    friend auto & operator<<(std::ostream & stream, Rational const & rational) {
        return stream << rational.m_num << '/' << rational.m_den;
    }

private:
    void reduce() {
        if (m_den < 0) {
            m_num = -m_num;
            m_den = -m_den;
        }
        auto gcd = std::gcd(m_num, m_den);
        m_num /= gcd;
        m_den /= gcd;
    }

    T m_num, m_den;
};

auto equal(double x, double y, double epsilon = 1e-6) {
    return std::abs(x - y) < epsilon;
}

int main() {
    Rational<int> x = {1, 1}, y(2, 1);

    std::vector<int> vector_2(5);
    std::vector<int> vector_3 = {1, 2, 3, 4, 5};

    assert(equal(static_cast<double>(x), 1));

    assert((x += y) == Rational<int>(+3, 1));
    assert((x -= y) == Rational<int>(+1, 1));
    assert((x *= y) == Rational<int>(+2, 1));
    assert((x /= y) == Rational<int>(+1, 1));

    assert((x++) == Rational<int>(+1, 1));
    assert((x--) == Rational<int>(+2, 1));
    assert((++y) == Rational<int>(+3, 1));
    assert((--y) == Rational<int>(+2, 1));

    [[maybe_unused]] auto z = 0;

    assert((x + y) == Rational<int>(+3, 1));
    assert((x - y) == Rational<int>(-1, 1));
    assert((x * y) == Rational<int>(+2, 1));
    assert((x / y) == Rational<int>(+1, 2));

    assert((x += 1) == Rational<int>(+2, 1));
    assert((x + 1) == Rational<int>(+3, 1));
    assert((1 + y) == Rational<int>(+3, 1));
    assert((1 + 1) == Rational<int>(+2, 1));

    assert((x < y) == 0);
    assert((x > y) == 0);
    assert((x <= y) == 1);
    assert((x >= y) == 1);
    assert((x == y) == 1);
    assert((x != y) == 0);

    std::stringstream stream_1("1/2");
    std::stringstream stream_2;

    stream_1 >> x;
    stream_2 << x;

    assert(stream_2.str() == stream_1.str());

    return 0;
}