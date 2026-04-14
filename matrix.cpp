#include "matrix.h"

using namespace std;

template<typename T>
Matrix<T>::Matrix() : rows(0), cols(0), data(nullptr) {}

template<typename T>
Matrix<T>::Matrix(size_t r, size_t c) : rows(r), cols(c) {
    data = new T*[rows];
    for (size_t i = 0; i < rows; ++i) {
        data[i] = new T[cols]();
    }
}

template<typename T>
Matrix<T>::Matrix(const Matrix& other) : rows(other.rows), cols(other.cols) {
    data = new T*[rows];
    for (size_t i = 0; i < rows; ++i) {
        data[i] = new T[cols];
        for (size_t j = 0; j < cols; ++j) {
            data[i][j] = other.data[i][j];
        }
    }
}

template<typename T>
Matrix<T>::~Matrix() {
    if (data) {
        for (size_t i = 0; i < rows; ++i) {
            delete[] data[i];
        }
        delete[] data;
    }
}

template<typename T>
Matrix<T>& Matrix<T>::operator=(const Matrix& other) {
    if (this != &other) {

        if (data) {
            for (size_t i = 0; i < rows; ++i) {
                delete[] data[i];
            }
            delete[] data;
        }
        
        rows = other.rows;
        cols = other.cols;
        
        data = new T*[rows];
        for (size_t i = 0; i < rows; ++i) {
            data[i] = new T[cols];
            for (size_t j = 0; j < cols; ++j) {
                data[i][j] = other.data[i][j];
            }
        }
    }
    return *this;
}

template<typename T>
void Matrix<T>::Set(size_t i, size_t j, const T& value) {
    if (i >= rows || j >= cols) {
        throw out_of_range("Matrix index out of range");
    }
    data[i][j] = value;
}

template<typename T>
T Matrix<T>::Get(size_t i, size_t j) const {
    if (i >= rows || j >= cols) {
        throw out_of_range("Matrix index out of range");
    }
    return data[i][j];
}

template<typename T>
Matrix<T> Matrix<T>::operator+(const Matrix<T>& other) const {
    if (rows != other.rows || cols != other.cols) {
        throw invalid_argument("Matrix dimensions must match for addition");
    }
    
    Matrix<T> result(rows, cols);
    for (size_t i = 0; i < rows; ++i) {
        for (size_t j = 0; j < cols; ++j) {
            result.data[i][j] = data[i][j] + other.data[i][j];
        }
    }
    return result;
}

template<typename T>
Matrix<T> Matrix<T>::operator*(const Matrix<T>& other) const {
    if (cols != other.rows) {
        throw invalid_argument("Matrix dimensions must match for multiplication (A.cols == B.rows)");
    }
    
    Matrix<T> result(rows, other.cols);
    for (size_t i = 0; i < rows; ++i) {
        for (size_t j = 0; j < other.cols; ++j) {
            T sum = T();
            for (size_t k = 0; k < cols; ++k) {
                sum = sum + data[i][k] * other.data[k][j];
            }
            result.data[i][j] = sum;
        }
    }
    return result;
}

template<typename T>
ostream& operator<<(ostream& os, const Matrix<T>& m) {
    os << "Matrix " << m.rows << "x" << m.cols << ":" << endl;
    for (size_t i = 0; i < m.rows; ++i) {
        for (size_t j = 0; j < m.cols; ++j) {
            os << m.data[i][j] << "\t";
        }
        os << endl;
    }
    return os;
}

template<typename T>
istream& operator>>(istream& is, Matrix<T>& m) {
    cout << "Enter number of rows and columns: ";
    is >> m.rows >> m.cols;
    
    if (m.data) {
        for (size_t i = 0; i < m.rows; ++i) {
            delete[] m.data[i];
        }
        delete[] m.data;
    }
    
    m.data = new T*[m.rows];
    for (size_t i = 0; i < m.rows; ++i) {
        m.data[i] = new T[m.cols];
        for (size_t j = 0; j < m.cols; ++j) {
            cout << "Enter element [" << i << "][" << j << "]: ";
            is >> m.data[i][j];
        }
    }
    return is;
}

template class Matrix<int>;
template class Matrix<double>;

template ostream& operator<< <int>(ostream&, const Matrix<int>&);
template ostream& operator<< <double>(ostream&, const Matrix<double>&);