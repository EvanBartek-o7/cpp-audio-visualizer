#ifndef __VEC3_HPP__
#define __VEC3_HPP__
#include <cmath>

template <typename T>
class Tvec3
{
private:
    T components[3];

public:
    Tvec3() : components{0, 0, 0}, x(components[0]), y(components[1]), z(components[2])
    {
    }

    Tvec3(const Tvec3& cp) : Tvec3()
    {
        x = cp.x;
        y = cp.y;
        z = cp.z;
    }

    Tvec3(T xVal, T yVal, T zVal) : Tvec3()
    {
        x = xVal;
        y = yVal;
        z = zVal;
    }

    Tvec3& operator=(const Tvec3& cp)
    {
        if (this == &cp)
        {
            return *this;
        }

        this->x = cp.x;
        this->y = cp.y;
        this->z = cp.z;
        return *this;
    }

    bool operator==(const Tvec3& other) const
    {
        return (this->x == other.x) && (this->y == other.y) && (this->z == other.z);
    }

    Tvec3 operator+(const Tvec3& other) const
    {
        return Tvec3(this->x + other.x, this->y + other.y, this->z + other.z);
    }

    Tvec3 operator-(const Tvec3& other) const
    {
        return *this + (other * T(-1));
    }

    Tvec3 operator*(T scalar) const
    {
        return Tvec3(this->x * scalar, this->y * scalar, this->z * scalar);
    }

    T dot(const Tvec3& other) const
    {
        return this->x * other.x + this->y * other.y + this->z * other.z;
    }

    float magnitude() const
    {
        return std::sqrt(this->x * this->x + this->y * this->y + this->z * this->z);
    }

    Tvec3 unit() const
    {
        float mag = magnitude();
        if (mag == 0.0f)
        {
            return Tvec3(0, 0, 0);
        }
        return Tvec3(this->x / mag, this->y / mag, this->z / mag);
    }

    Tvec3 cross(const Tvec3& other) const
    {
        return Tvec3(
            this->y * other.z - this->z * other.y,
            this->z * other.x - this->x * other.z,
            this->x * other.y - this->y * other.x
        );
    }

    T& operator[](int index)
    {
        constexpr int MAX_INDEX = 2;
        if (index < 0 || index > MAX_INDEX)
        {
            return components[0];
        }
        return components[index];
    }

    const T& operator[](int index) const
    {
        constexpr int MAX_INDEX = 2;
        if (index < 0 || index > MAX_INDEX)
        {
            return components[0];
        }
        return components[index];
    }

    Tvec3& operator+=(const Tvec3& other)
    {
        this->x += other.x;
        this->y += other.y;
        this->z += other.z;
        return *this;
    }

    Tvec3& operator-=(const Tvec3& other)
    {
        this->x -= other.x;
        this->y -= other.y;
        this->z -= other.z;
        return *this;
    }

    Tvec3& operator*=(T scalar)
    {
        this->x *= scalar;
        this->y *= scalar;
        this->z *= scalar;
        return *this;
    }

    T& x, &y, &z;
};

typedef Tvec3<float> vec3;
typedef Tvec3<int>   ivec3;

template <>
inline float Tvec3<int>::magnitude() const
{
    return std::abs(this->x) + std::abs(this->y) + std::abs(this->z);
}

template <>
inline Tvec3<int> Tvec3<int>::unit() const
{
    if (magnitude() == 0)
    {
        return Tvec3<int>(0, 0, 0);
    }

    return Tvec3<int>(
        (this->x > 0 ? 1 : (this->x < 0 ? -1 : 0)),
        (this->y > 0 ? 1 : (this->y < 0 ? -1 : 0)),
        (this->z > 0 ? 1 : (this->z < 0 ? -1 : 0))
    );
}

#endif