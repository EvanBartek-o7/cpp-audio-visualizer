#ifndef __VEC_HPP__
#define __VEC_HPP__
#include <cmath>

template <typename T>
class Tvec2
{
private:
	T components[2];//Spec says to make this private, and generally member data is private as the class protects its encapsulated data
public:
	Tvec2() : components{0, 0}, x(components[0]),
		y(components[1])
	{

	}
	Tvec2(const Tvec2& cp) : Tvec2() //Constructor delegation
	{
		x = cp.x;
		y = cp.y;
	}
	Tvec2(T _x, T _y) : Tvec2() //Constructor delegation
	{
		x = _x;
		y = _y;
	}
	Tvec2& operator=(const Tvec2& cp) //This is not a constructor, if this function is invoked then the object already exists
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
        if ((this->x == other.x) && (this->y == other.y)){
            return true;
        }
        return false;
    }

    Tvec2 operator+(const Tvec2& other) const
    {
        Tvec2 result = Tvec2(this->x+other.x, this->y+other.y);
        return result;
    }

    Tvec2 operator*(T scalar) const
    {
        Tvec2 result = Tvec2(this->x*scalar, this->y*scalar);
        return result;

    }

    Tvec2 operator-(const Tvec2& other) const
    {
        //a + (-1)b
        return *this + (other * T(-1));
    }

    // a1 * b1 + a2*b2
    T dot(const Tvec2& other) const
    {
        return this->x * other.x + this->y * other.y;   
    }

    float magnitude() const
    {
        float mag = std::sqrt(this->x*this->x + this->y*this->y);
        return mag;
    }

    Tvec2 unit() const
    {
        float mag = magnitude();
        if (mag == 0.0f){
            // print to std err
            return Tvec2(0, 0);
        }
        Tvec2 result = Tvec2(this->x / mag, this->y / mag);
        return result;
    }

    T& operator[](int index)
    {
        //only works for x and y
        if (index < 0 || index > 1) {
            //add print to std err idk how lol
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
typedef Tvec2<int> ivec2;

// specialized methods for ivec2
template <>
float Tvec2<int>::magnitude() const
{
    //  manhattan distance calc
    float result = std::abs(this->x) + std::abs(this->y);
    return result;
}

// Specialized unit for ivec2 (Tvec2<int>)
template <>
Tvec2<int> Tvec2<int>::unit() const
{

    //  return direction vector with largest component
    int absX = (this->x < 0) ? -this->x : this->x;
    int absY = (this->y < 0) ? -this->y : this->y;
    // jank calc max 
    int maxVal = (absX > absY) ? absX : absY;
    
    if (maxVal == 0) return Tvec2<int>(0, 0);
    
    Tvec2<int> result = Tvec2<int>(
        (this->x > 0 ? 1 : (this->x < 0 ? -1 : 0)),
        (this->y > 0 ? 1 : (this->y < 0 ? -1 : 0))
    );
    return result;
}

#endif
