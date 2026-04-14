#include <iostream>
#include <string>
#include <vector>
#include "contains.h"
#include "change.h"
#include "matrix.h"
#include "polynomial.h"
#include "complex.h"

using namespace std;

template class Matrix<int>;
template class Matrix<double>;
template class Polynomial<int>;
template class Polynomial<double>;
template class Polynomial<Complex>;

int main() {
    cout << "--- Contains ---\n\n";
    
    int intArr[] = {1, 2, 3, 4, 5};
    cout << "Array (int): 1 2 3 4 5" << endl;
    cout << "contains(3)? " << (contains(3, intArr, 5) ? "true" : "false") << endl;
    cout << "contains(10)? " << (contains(10, intArr, 5) ? "true" : "false") << endl;
    
    double doubleArr[] = {1.1, 2.2, 3.3, 4.4};
    cout << "\nArray (double): 1.1 2.2 3.3 4.4" << endl;
    cout << "contains(2.2)? " << (contains(2.2, doubleArr, 4) ? "true" : "false") << endl;
    cout << "contains(5.5)? " << (contains(5.5, doubleArr, 4) ? "true" : "false") << endl;
    
    string strArr[] = {"apple", "banana", "cherry", "date"};
    cout << "\nArray (string): apple banana cherry date" << endl;
    cout << "contains(\"cherry\")? " << (contains(string("cherry"), strArr, 4) ? "true" : "false") << endl;
    cout << "contains(\"grape\")? " << (contains(string("grape"), strArr, 4) ? "true" : "false") << endl;
    
    cout << "\n\n--- Change ---\n\n";
    
    int intArr2[] = {10, 20, 30, 40, 50};
    cout << "Original array (int): ";
    for (int i = 0; i < 5; ++i) cout << intArr2[i] << " ";
    cout << endl;
    
    change(20, 40, intArr2, 5);
    cout << "After swap: ";
    for (int i = 0; i < 5; ++i) cout << intArr2[i] << " ";
    cout << endl;
    
    cout << "\nTrying to swap non-existent element:" << endl;
    change(20, 100, intArr2, 5);
    
    string strArr2[] = {"cat", "dog", "bird", "fish"};
    cout << "\nOriginal array (string): ";
    for (int i = 0; i < 4; ++i) cout << strArr2[i] << " ";
    cout << endl;
    
    change(string("dog"), string("fish"), strArr2, 4);
    cout << "After swap: ";
    for (int i = 0; i < 4; ++i) cout << strArr2[i] << " ";
    cout << endl;
    
    cout << "\n\n--- Matrix class ---\n\n";
    
    Matrix<int> m1(2, 2);
    m1.Set(0, 0, 1);
    m1.Set(0, 1, 2);
    m1.Set(1, 0, 3);
    m1.Set(1, 1, 4);
    
    Matrix<int> m2(2, 2);
    m2.Set(0, 0, 5);
    m2.Set(0, 1, 6);
    m2.Set(1, 0, 7);
    m2.Set(1, 1, 8);
    
    cout << "Matrix A (int):\n" << m1 << "\n";
    cout << "Matrix B (int):\n" << m2 << "\n";
    
    Matrix<int> m3 = m1 + m2;
    cout << "A + B:\n" << m3 << "\n";
    
    Matrix<int> m4 = m1 * m2;
    cout << "A * B:\n" << m4 << "\n";
    
    Matrix<double> d1(2, 2);
    d1.Set(0, 0, 1.5);
    d1.Set(0, 1, 2.5);
    d1.Set(1, 0, 3.5);
    d1.Set(1, 1, 4.5);
    
    Matrix<double> d2(2, 2);
    d2.Set(0, 0, 0.5);
    d2.Set(0, 1, 1.5);
    d2.Set(1, 0, 2.5);
    d2.Set(1, 1, 3.5);
    
    cout << "Matrix A (double):\n" << d1 << "\n";
    cout << "Matrix B (double):\n" << d2 << "\n";
    cout << "A + B (double):\n" << (d1 + d2) << "\n";
    
    cout << "--- Polynomial class---\n\n";
    
    vector<int> intCoeffs = {1, 2, 3}; 
    Polynomial<int> p1(intCoeffs);
    Polynomial<int> p2(5);  
    
    cout << "Polynomial p1 (int): " << p1 << endl;
    cout << "Polynomial p2 (int): " << p2 << endl;
    cout << "p1 + p2 = " << (p1 + p2) << endl;
    cout << "p1 * p2 = " << (p1 * p2) << endl;
    cout << "p1(2) = " << p1(2) << endl;
    cout << "Degree of p1 = " << p1.Degree() << endl;
    cout << "Coefficient of x^1 = " << p1[1] << endl;
    
    vector<Complex> complexCoeffs = {
        Complex(1, 0),   
        Complex(0, 1),  
        Complex(2, 0)    
    };
    Polynomial<Complex> cp(complexCoeffs);
    Polynomial<Complex> cp2(Complex(1, 1));
    
    cout << "\nPolynomial cp (Complex): " << cp << endl;
    cout << "Polynomial cp2 (Complex): " << cp2 << endl;
    cout << "cp + cp2 = " << (cp + cp2) << endl;
    cout << "cp * cp2 = " << (cp * cp2) << endl;
    cout << "cp(1 + i) = " << cp(Complex(1, 1)) << endl;
    
    cout << "\n--- Comparison operators ---" << endl;
    Polynomial<int> p3(vector<int>{1, 2, 3});
    Polynomial<int> p4(vector<int>{1, 2, 3});
    Polynomial<int> p5(vector<int>{1, 2, 4});
    
    cout << "p3 = " << p3 << ", p4 = " << p4 << endl;
    cout << "p3 == p4? " << (p3 == p4 ? "true" : "false") << endl;
    cout << "p3 == p5? " << (p3 == p5 ? "true" : "false") << endl;
    
    cout << "\n--- Scalar operations ---" << endl;
    cout << "p1 + 10 = " << (p1 + 10) << endl;
    cout << "p1 * 3 = " << (p1 * 3) << endl;
    
    cout << "\n--- Compound operators ---" << endl;
    Polynomial<int> p6(vector<int>{1, 1});
    cout << "p6 = " << p6 << endl;
    p6 += Polynomial<int>(vector<int>{1, 1});
    cout << "p6 += (1 + x) = " << p6 << endl;
    p6 *= Polynomial<int>(vector<int>{1, 1});
    cout << "p6 *= (1 + x) = " << p6 << endl;
    
    return 0;
}