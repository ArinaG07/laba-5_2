#pragma once
#include <iostream>

using namespace std;

class Complex {
private:
    double re, im;
public:
    Complex(double r = 0, double i = 0) : re(r), im(i) {}
    
    Complex operator+(const Complex& other) const { 
        return Complex(re + other.re, im + other.im); 
    }
    
    Complex operator-(const Complex& other) const { 
        return Complex(re - other.re, im - other.im); 
    }
    
    Complex operator-() const {   
        return Complex(-re, -im);
    }
    
    Complex operator*(const Complex& other) const { 
        return Complex(re * other.re - im * other.im, re * other.im + im * other.re); 
    }
    
    bool operator==(const Complex& other) const { 
        return re == other.re && im == other.im; 
    }
    
    friend ostream& operator<<(ostream& os, const Complex& c) {
    if (c.im == 0) {
        os << c.re;
    } else if (c.re == 0) {
        os << c.im << "i";
    } else {
        os << c.re;
        if (c.im >= 0) os << "+";
        os << c.im << "i";
    }
    return os;
}
};