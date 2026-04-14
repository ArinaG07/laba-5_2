#pragma once
#include <iostream>
#include <stdexcept>

using namespace std;

template<typename T>

class Matrix {
private:
    T** data;        
    size_t rows;     
    size_t cols;     

public:
    Matrix();
    Matrix(size_t r, size_t c);
    Matrix(const Matrix& other);
    ~Matrix();

    Matrix& operator=(const Matrix& other);

    void Set(size_t i, size_t j, const T& value);
    T Get(size_t i, size_t j) const;

    Matrix<T> operator+(const Matrix<T>& other) const;
    Matrix<T> operator*(const Matrix<T>& other) const;

    template<typename U>
    friend ostream& operator<<(ostream& os, const Matrix<U>& m);
    
    template<typename U>
    friend istream& operator>>(istream& is, Matrix<U>& m);

    size_t getRows() const { return rows; }
    size_t getCols() const { return cols; }
};