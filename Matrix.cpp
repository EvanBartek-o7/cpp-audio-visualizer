#include "Matrix.hpp"

Matrix::Matrix() : components{{0, 0, 0}, {0, 0, 0}, {0, 0, 0}}
{
}

Matrix::Matrix(float _data[3][3])
{
    for (int i = 0; i < 3; i++)
    {
        for (int j = 0; j < 3; j++)
        {
            this->components[i][j] = _data[i][j];
        }
    }
}

Matrix::Matrix(const Matrix& cp)
{
    for (int i = 0; i < 3; i++)
    {
        for (int j = 0; j < 3; j++)
        {
            this->components[i][j] = cp.components[i][j];
        }
    }
}

Matrix& Matrix::operator=(const Matrix& cp)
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

bool Matrix::operator==(const Matrix& other) const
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

Matrix Matrix::operator*(const Matrix& other) const
{
    Matrix result = Matrix();

    for (int i = 0; i < 3; i++)
    {
        for (int j = 0; j < 3; j++)
        {
            float sum = 0.0f;
            for(int k = 0; k < 3; k++){
                sum += this->components[i][k] * other.components[k][j];
            }
            result.components[i][j] = sum;
        }
    }

    return result;
}

Matrix Matrix::transpose() const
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