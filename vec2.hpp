#ifndef __VEC_HPP__
#define __VEC_HPP__
#include <cmath>

template <typename T>
class Tvec2
{
private:
    T components[2];

public:
    Tvec2() : components{0, 0}, x(components[0]), y(components[1])
    {
    }

    Tvec2(const Tvec2& cp) : Tvec2()
    {
        x = cp.x;
        y = cp.y;
    }

    Tvec2(T xVal, T yVal) : Tvec2()
    {
        x = xVal;
        y = yVal;
    }

    Tvec2& operator=(const Tvec2& cp)
    {
        if (this == &cp)
        {
            return *this;
        }

        this->x = cp.x;
        this->y = cp.y;
        return *this;
    }

    bool operator==(const Tvec2& other) const
    {
        return (this->x == other.x) && (this->y == other.y);
    }

    Tvec2 operator+(const Tvec2& other) const
    {
        return Tvec2(this->x + other.x, this->y + other.y);
    }

    Tvec2 operator*(T scalar) const
    {
        return Tvec2(this->x * scalar, this->y * scalar);
    }

    Tvec2 operator-(const Tvec2& other) const
    {
        return *this + (other * T(-1));
    }

    T dot(const Tvec2& other) const
    {
        return this->x * other.x + this->y * other.y;
    }

    float magnitude() const
    {
        return std::sqrt(this->x * this->x + this->y * this->y);
    }

    Tvec2 unit() const
    {
        float mag = magnitude();
        if (mag == 0.0f)
        {
            return Tvec2(0, 0);
        }
        return Tvec2(this->x / mag, this->y / mag);
    }

    T& operator[](int index)
    {
        constexpr int MAX_INDEX = 1;
        if (index < 0 || index > MAX_INDEX)
        {
            return components[0];
        }
        return components[index];
    }

    Tvec2& operator+=(const Tvec2& other)
    {
        this->x += other.x;
        this->y += other.y;
        return *this;
    }

    Tvec2& operator-=(const Tvec2& other)
    {
        this->x -= other.x;
        this->y -= other.y;
        return *this;
    }

    Tvec2& operator*=(T scalar)
    {
        this->x *= scalar;
        this->y *= scalar;
        return *this;
    }

    T& x, &y;
};

typedef Tvec2<float> vec2;
typedef Tvec2<int>   ivec2;

template <>
inline float Tvec2<int>::magnitude() const
{
    return std::abs(this->x) + std::abs(this->y);
}

template <>
inline Tvec2<int> Tvec2<int>::unit() const
{
    if (magnitude() == 0)
    {
        return Tvec2(0, 0);
    }

    return Tvec2<int>(
        (this->x > 0 ? 1 : (this->x < 0 ? -1 : 0)),
        (this->y > 0 ? 1 : (this->y < 0 ? -1 : 0))
    );
}

#endif