#ifndef __VEC_HPP__
#define __VEC_HPP__
#include <cmath>
//The code code and scope immediately following a template statement is templated
//	So, because we have the class scope below, all T's in the scope refer to this template statement
template <typename T>
class Tvec2
{
private:
	T components[2];//Spec says to make this private, and generally member data is private as the class protects its encapsulated data
public:
	//Constructors have no return type, and must be the same name as the class name
	//	arrays get initialized with curly braces as seen below in the initializer list for the components array -- i.e., both elements are set to 0
	//	reference variables must be set in the initializer list space because they can only be set equal to something when they are declared (i.e., set one time)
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

    const T& operator[](int index) const
    {
        if (index < 0 || index > 1) {
            //add stderr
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
 
//The typedef statement below let's us make an "alias" name for a given type
//	The type here is a Tvec2<float>, which is to say a Tvec2 class with a float for the template argument
//		Template arguments go inside <> braces
//Technically, this means the library will include the original type name, but the client did not say this would be an issue :P
//	so, we are doing it this way to minimize the code we write (by using a templated class)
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


//Complete the vec3 and ivec3 by completing the code below, followed by typedef to appropriate alias names
//Note, because template statements only apply to the next line of code (and scope) we need to declare another template for the Tvec3 scope
template <typename T>
class Tvec3
{
private:
    T components[3];
public:
    // Constructors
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
        
        // no / by 0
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
        // got formula from google
        Tvec3 result = Tvec3(
            this->y * other.z - this->z * other.y, 
            this->z * other.x - this->x * other.z, 
            this->x * other.y - this->y * other.x);
        return result;
    }
    
    T& operator[](int index)
    {
        if (index < 0 || index > 2) {
            //add stderr
            return components[0];
        }
        return components[index];
    }
    
    const T& operator[](int index) const
    {
        if (index < 0 || index > 2) {
            //add stderr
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

// Typedefs
typedef Tvec3<float> vec3;
typedef Tvec3<int> ivec3;

template <>
float Tvec3<int>::magnitude() const
{
    // manhattan distance calc
    float result = std::abs(this->x) + std::abs(this->y) + std::abs(this->z);
    return result;
}

// Specialized methods for ivec3
template <>
Tvec3<int> Tvec3<int>::unit() const
{
    //  return direction vector with components as -1, 0, or 1
    int absX = (this->x < 0) ? -this->x : this->x;
    int absY = (this->y < 0) ? -this->y : this->y;
    int absZ = (this->z < 0) ? -this->z : this->z;
    
    // jank max
    int maxVal = absX;
    if (absY > maxVal) maxVal = absY;
    if (absZ > maxVal) maxVal = absZ;
    
    if (maxVal == 0) return Tvec3<int>(0, 0, 0);
    
    Tvec3<int> result = Tvec3<int>(
        (this->x > 0 ? 1 : (this->x < 0 ? -1 : 0)),
        (this->y > 0 ? 1 : (this->y < 0 ? -1 : 0)),
        (this->z > 0 ? 1 : (this->z < 0 ? -1 : 0))
    );
    return result;
}

// *NOTE, I was considering making a helper traversal function but idk how to do callback stuff in cpp. so its just gona have a bunch of loops lol
class Matrix
{
private:
    float components[3][3];
public:
    Matrix() : components{{0, 0, 0}, {0, 0, 0}, {0, 0, 0}}
    {
    }
    
    Matrix(float _data[3][3])
    {
        // manually copy in the float s over
        for (int i = 0; i < 3; i++)
        {
            for (int j = 0; j < 3; j++)
            {
                this->components[i][j] = _data[i][j];
            }
        }
    }
    
    Matrix(const Matrix& cp)
    {
        for (int i = 0; i < 3; i++)
        {
            for (int j = 0; j < 3; j++)
            {
                this->components[i][j] = cp.components[i][j];
            }
        }
    }
    
    Matrix& operator=(const Matrix& cp)
    {
        if (this == &cp)
	    {
		    return *this;
	    }

        for (int i = 0; i < 3; i++)
        {
            for (int j = 0; j < 3; j++)
            {
                this->components[i][j] = cp.components[i][j];
            }
        }

		return *this;
    }
    
    bool operator==(const Matrix& other) const
    {
        for (int i = 0; i < 3; i++)
        {
            for (int j = 0; j < 3; j++)
            {
                if(!(this->components[i][j] == other.components[i][j])){
                    return false;
                }
            }
        }
        return true;
    }
    
    // used this: https://d138zd1ktt9iqe.cloudfront.net/media/seo_landing_files/multiplication-of-matrices-of-order-3-x-3-1627879219.png
    Matrix operator*(const Matrix& other) const
    {
        Matrix result = Matrix();

        for (int i = 0; i < 3; i++)
        {
            for (int j = 0; j < 3; j++)
            {
                float sum = 0.0f;
                for(int k = 0; k <3; k++){
                    sum += this->components[i][k] * other.components[k][j];
                }
                result.components[i][j] = sum;
            }
        }

        return result;
    }
    
    Matrix transpose() const
    {
        Matrix result = Matrix();

        for (int i = 0; i < 3; i++)
        {
            for (int j = 0; j < 3; j++)
            {
                result.components[i][j] = this->components[j][i];
            }
        }

        return result;
    }
    // *Note would like to add [] overide bc its annoying writing tests, but i wont bc the requirements want no extra pub methods
};

#endif
