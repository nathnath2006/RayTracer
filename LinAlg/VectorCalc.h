#ifndef RAYTRACER_VECTORCALC_H
#define RAYTRACER_VECTORCALC_H

#include <vector>
#include <math.h>
#include <iomanip>
#include <iostream>
#include <stdexcept>

template <class Vec>
class Vector {

public:

    //Default constructor
    Vector();

    //Constructor if we want to specify the number of dimensions
    Vector(int numDim);

    //Constructor if we want to input data
    Vector(std::vector<Vec> inputData);

    ~Vector() = default;

    int GetNumDims() const;

    // Value manipulation
    int GetValue(int index) const;
    void SetValue(int index, Vec value);

    //VectorNormalization
    //New
    Vec Norm();
    //Inplace
    Vector<Vec> NormalizedVector();

    //In place normalization
    void Normalize();

    //Overloaded operators for vector operations
    Vector<Vec> operator+ (const Vector<Vec> &other) const;
    Vector<Vec> operator- (const Vector<Vec> &other) const;
    Vector<Vec> operator* (const Vec &other) const;

    //Static functions for cross and dot products
    static Vec dot(const Vector<Vec> &u, const Vector<Vec> &v);
    static Vector cross(const Vector<Vec> &u, const Vector<Vec> &v);



private:
    std::vector<Vec> m_vectorData;
    int m_numDims;

};

/*********************************
 * Template function definition
********************************/

/*
 Constructors
*/

// Default
template<class Vec>
Vector<Vec>::Vector() {
    m_numDims = 0;
    m_vectorData = std::vector<Vec>();
}

// Constructor for set dimension
template<class Vec>
Vector<Vec>::Vector(int numDim) {
    m_numDims = numDim;
    m_vectorData = std::vector<Vec>(numDim, static_cast<Vec>(0.0));
}

// Constructor fo set data
template<class Vec>
Vector<Vec>::Vector(std::vector<Vec> inputData) {
    m_numDims = inputData.size();
    m_vectorData = inputData;
}

/*
 Fuctions handling in-vector manipulations
*/

template <class Vec>
int Vector<Vec>::GetNumDims() const {
    return m_numDims;
}

template<class Vec>
int Vector<Vec>::GetValue(int index) const {
    return m_vectorData[index];
}

template<class Vec>
void Vector<Vec>::SetValue(int index, Vec value) {
    m_vectorData[index] = value;
}

/*
 Fuctions for in-vector computations
*/

template<class Vec>
Vec Vector<Vec>::Norm() {
    Vec Sum = static_cast<Vec>(0.0);
    for (int i = 0; i < m_numDims; ++i) {
        Sum +=  (m_vectorData.at(i) * m_vectorData.at(i));
    }

    return sqrt(Sum);
}

template<class Vec>
void Vector<Vec>::Normalize() {
    Vec vecNorm = this->Norm();

    for (int i = 0; i < m_numDims; ++i) {
        Vec temp = m_vectorData.at(i) * (static_cast<Vec>(1.0) / vecNorm);
        m_vectorData.at(i) = temp;
    }
}

template<class Vec>
Vector<Vec> Vector<Vec>::NormalizedVector() {
    Vec vecNorm = this->Norm();

    Vector<Vec> result(m_vectorData);
    return result * (static_cast<Vec>(1.0) / vecNorm);

}

/*
 Operators overload
*/

template <class Vec>
Vector<Vec> Vector<Vec>::operator+ (const Vector<Vec> &other) const {

    //check size of the two vectors.
    if (m_numDims != other.m_numDims)
        throw std::invalid_argument("Vectors dimensions do not match");

    Vector<Vec> result(m_numDims);
    for (int i = 0; i < m_numDims; ++i) {
        result.SetValue(i, (m_vectorData.at(i) + other.m_vectorData.at(i)));
    }
    return result;

}

template <class Vec>
Vector<Vec> Vector<Vec>::operator- (const Vector<Vec> &other) const {

    //check size of the two vectors.
    if (m_numDims != other.m_numDims)
        throw std::invalid_argument("Vectors dimensions do not match");

    Vector<Vec> result(m_numDims);
    for (int i = 0; i < m_numDims; ++i) {
        result.SetValue(i, (m_vectorData.at(i) - other.m_vectorData.at(i)));
    }
    return result;
}

template<class Vec>
Vector<Vec> Vector<Vec>::operator* (const Vec &other) const {

    Vector<Vec> result(m_numDims);
    for (int i = 0; i < m_numDims; ++i) {
        result.SetValue(i, m_vectorData.at(i) * other);
    }
    return result;

}

/*
 Static functions
*/

template<class Vec>
Vec Vector<Vec>::dot(const Vector<Vec> &u, const Vector<Vec> &v) {

    if (u.m_numDims != v.m_numDims) {
        throw::std::invalid_argument("Vector dimensions do not match for the dot product");
    }

    Vec Sum = static_cast<Vec>(0.0);
    for (int i = 0; i < u.m_numDims; ++i) {
        Sum += u.m_vectorData.at(i) * v.m_vectorData.at(i);
    }
    return Sum;
}

template<class Vec>
Vector<Vec> Vector<Vec>::cross(const Vector<Vec> &u, const Vector<Vec> &v) {

    if (u.m_numDims != v.m_numDims) {
        throw::std::invalid_argument("Vector dimensions do not match for the cross product");
    }

    // Not implemented for all valid dimensions because I don't need to
    if (u.m_numDims != 3) {
        throw::std::invalid_argument("You can only use cross product for 3 dimensional vectors");
    }

    std::vector<Vec> result;
    result.push_back((u.m_vectorData.at(1) * v.m_vectorData.at(2)) - (u.m_vectorData.at(2) * v.m_vectorData.at(1)));
    result.push_back(-((u.m_vectorData.at(0) * v.m_vectorData.at(2)) - (u.m_vectorData.at(2) * v.m_vectorData.at(0))));
    result.push_back((u.m_vectorData.at(0) * v.m_vectorData.at(1)) - (u.m_vectorData.at(1) * v.m_vectorData.at(0)));

    return result;
}
#endif //RAYTRACER_VECTORCALC_H