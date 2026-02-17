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
    
    Tvec3(T _x, T _y, T _z) : Tvec3()
    {
        x = _x;
        y = _y;
        z = _z;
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
        if ((this->x == other.x) && (this->y == other.y) && (this->z == other.z)){
            return true;
        }
        return false;
    }
    
    Tvec3 operator+(const Tvec3& other) const
    {
        Tvec3 result = Tvec3(this->x + other.x, this->y + other.y, this->z + other.z);
        return result;
    }
    
    Tvec3 operator-(const Tvec3& other) const
    {
        Tvec3 result = *this + (other * T(-1));
        return result;
    }
    
    Tvec3 operator*(T scalar) const
    {
        Tvec3 result = Tvec3(this->x * scalar, this->y * scalar, this->z * scalar);
        return result;
    }
    
    T dot(const Tvec3& other) const
    {
        T result = this->x * other.x + this->y * other.y + this->z * other.z;
        return result;
    }
    
    float magnitude() const
    {
        float result = std::sqrt(this->x * this->x + this->y * this->y + this->z * this->z);
        return result;
    }
    
    Tvec3 unit() const
    {
        float mag = magnitude();
        
        if (mag == 0.0f)
        {
            Tvec3 result = Tvec3(0, 0, 0);
            return result;
        }
        
        T resultX = this->x / mag;
        T resultY = this->y / mag;
        T resultZ = this->z / mag;
        Tvec3 result = Tvec3(resultX, resultY, resultZ);
        return result;
    }
    
    Tvec3 cross(const Tvec3& other) const
    {
        Tvec3 result = Tvec3(
            this->y * other.z - this->z * other.y, 
            this->z * other.x - this->x * other.z, 
            this->x * other.y - this->y * other.x);
        return result;
    }
    
    T& operator[](int index)
    {
        if (index < 0 || index > 2) {
            return components[0];
        }
        return components[index];
    }
    
    const T& operator[](int index) const
    {
        if (index < 0 || index > 2) {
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
typedef Tvec3<int> ivec3;

template <>
inline float Tvec3<int>::magnitude() const
{
    //manhattan distance
    float result = std::abs(this->x) + std::abs(this->y) + std::abs(this->z);
    return result;
}

template <>
inline Tvec3<int> Tvec3<int>::unit() const
{
    if (magnitude() == 0) return Tvec3<int>(0, 0, 0);
    
    Tvec3<int> result = Tvec3<int>(
        (this->x > 0 ? 1 : (this->x < 0 ? -1 : 0)),
        (this->y > 0 ? 1 : (this->y < 0 ? -1 : 0)),
        (this->z > 0 ? 1 : (this->z < 0 ? -1 : 0))
    );
    return result;
}

#endif