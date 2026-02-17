#ifndef MATRIX_HPP
#define MATRIX_HPP

class Matrix
{
private:
    float components[3][3];

public:
    Matrix();
    Matrix(float _data[3][3]);
    Matrix(const Matrix& cp);
    
    Matrix& operator=(const Matrix& cp);
    
    bool operator==(const Matrix& other) const;
    Matrix operator*(const Matrix& other) const;
    
    Matrix transpose() const;
};

#endif 