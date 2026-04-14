#pragma once
#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

template<typename T>
class Polynomial {
private:
    vector<T> coeffs;  

public:
    Polynomial();
    Polynomial(const vector<T>& coefficients);
    Polynomial(const T& constant);
    
    bool operator==(const Polynomial<T>& other) const;
    bool operator!=(const Polynomial<T>& other) const;
    
    Polynomial<T> operator+(const Polynomial<T>& other) const;
    Polynomial<T> operator-(const Polynomial<T>& other) const;
    Polynomial<T> operator*(const Polynomial<T>& other) const;
    
    Polynomial<T> operator+(const T& scalar) const;
    Polynomial<T> operator-(const T& scalar) const;
    Polynomial<T> operator*(const T& scalar) const;

    Polynomial<T>& operator+=(const Polynomial<T>& other);
    Polynomial<T>& operator*=(const Polynomial<T>& other);
    
    T operator[](size_t degree) const;
 
    size_t Degree() const;
    
    T operator()(const T& x) const;
    
    template<typename U>
    friend ostream& operator<<(ostream& os, const Polynomial<U>& p);
    
    const vector<T>& getCoeffs() const { return coeffs; }
};