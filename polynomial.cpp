#include "polynomial.h"
#include "complex.h"    
#include <iostream>
#include <stdexcept>

using namespace std;

template<typename T>
Polynomial<T>::Polynomial() : coeffs(1, T()) {}

template<typename T>
Polynomial<T>::Polynomial(const vector<T>& coefficients) : coeffs(coefficients) {
   
    while (coeffs.size() > 1 && coeffs.back() == T()) {
        coeffs.pop_back();
    }
}

template<typename T>
Polynomial<T>::Polynomial(const T& constant) : coeffs(1, constant) {}

template<typename T>
bool Polynomial<T>::operator==(const Polynomial<T>& other) const {
    size_t maxDeg = max(coeffs.size(), other.coeffs.size());
    for (size_t i = 0; i < maxDeg; ++i) {
        T c1 = (i < coeffs.size()) ? coeffs[i] : T();
        T c2 = (i < other.coeffs.size()) ? other.coeffs[i] : T();
        if (!(c1 == c2)) return false;
    }
    return true;
}

template<typename T>
bool Polynomial<T>::operator!=(const Polynomial<T>& other) const {
    return !(*this == other);
}

template<typename T>
Polynomial<T> Polynomial<T>::operator+(const Polynomial<T>& other) const {
    size_t maxSize = max(coeffs.size(), other.coeffs.size());
    vector<T> result(maxSize);
    
    for (size_t i = 0; i < maxSize; ++i) {
        T c1 = (i < coeffs.size()) ? coeffs[i] : T();
        T c2 = (i < other.coeffs.size()) ? other.coeffs[i] : T();
        result[i] = c1 + c2;
    }
    
    return Polynomial<T>(result);
}

template<typename T>
Polynomial<T> Polynomial<T>::operator-(const Polynomial<T>& other) const {
    size_t maxSize = max(coeffs.size(), other.coeffs.size());
    vector<T> result(maxSize);
    
    for (size_t i = 0; i < maxSize; ++i) {
        T c1 = (i < coeffs.size()) ? coeffs[i] : T();
        T c2 = (i < other.coeffs.size()) ? other.coeffs[i] : T();
        result[i] = c1 - c2;
    }
    
    return Polynomial<T>(result);
}

template<typename T>
Polynomial<T> Polynomial<T>::operator*(const Polynomial<T>& other) const {
    size_t newSize = coeffs.size() + other.coeffs.size() - 1;
    vector<T> result(newSize, T());
    
    for (size_t i = 0; i < coeffs.size(); ++i) {
        for (size_t j = 0; j < other.coeffs.size(); ++j) {
            result[i + j] = result[i + j] + coeffs[i] * other.coeffs[j];
        }
    }
    
    return Polynomial<T>(result);
}

template<typename T>
Polynomial<T> Polynomial<T>::operator+(const T& scalar) const {
    Polynomial<T> result = *this;
    if (result.coeffs.empty()) {
        result.coeffs.push_back(scalar);
    } else {
        result.coeffs[0] = result.coeffs[0] + scalar;
    }
    return result;
}

template<typename T>
Polynomial<T> Polynomial<T>::operator-(const T& scalar) const {
    Polynomial<T> result = *this;
    if (result.coeffs.empty()) {
        result.coeffs.push_back(-scalar);
    } else {
        result.coeffs[0] = result.coeffs[0] - scalar;
    }
    return result;
}

template<typename T>
Polynomial<T> Polynomial<T>::operator*(const T& scalar) const {
    vector<T> result(coeffs.size());
    for (size_t i = 0; i < coeffs.size(); ++i) {
        result[i] = coeffs[i] * scalar;
    }
    return Polynomial<T>(result);
}

template<typename T>
Polynomial<T>& Polynomial<T>::operator+=(const Polynomial<T>& other) {
    *this = *this + other;
    return *this;
}

template<typename T>
Polynomial<T>& Polynomial<T>::operator*=(const Polynomial<T>& other) {
    *this = *this * other;
    return *this;
}

template<typename T>
T Polynomial<T>::operator[](size_t degree) const {
    if (degree < coeffs.size()) {
        return coeffs[degree];
    }
    return T(); 
}

template<typename T>
size_t Polynomial<T>::Degree() const {
    return coeffs.size() - 1;
}

template<typename T>
T Polynomial<T>::operator()(const T& x) const {
    T result = T();
    T power = T(1);

    for (size_t i = 0; i < coeffs.size(); ++i) {
        result = result + coeffs[i] * power;
        power = power * x;
    }
    
    return result;
}

template<typename T>
ostream& operator<<(ostream& os, const Polynomial<T>& p) {
    if (p.coeffs.empty() || (p.coeffs.size() == 1 && p.coeffs[0] == T())) {
        os << "0";
        return os;
    }
    
    bool first = true;
    for (int i = p.coeffs.size() - 1; i >= 0; --i) {
        if (p.coeffs[i] == T()) continue;
        
        if (!first) {
            os << " + ";
        }
        
        if (i == 0) {
            os << p.coeffs[i];
        } else if (i == 1) {
            os << p.coeffs[i] << "x";
        } else {
            os << p.coeffs[i] << "x^" << i;
        }
        first = false;
    }
    return os;
}

template class Polynomial<int>;
template class Polynomial<double>;
template class Polynomial<Complex>;

template ostream& operator<< <int>(ostream&, const Polynomial<int>&);
template ostream& operator<< <double>(ostream&, const Polynomial<double>&);
template ostream& operator<< <Complex>(ostream&, const Polynomial<Complex>&);