#ifndef VECTOR_HPP
#define VECTOR_HPP

#include "Exceptions.hpp"
#include <cmath>
#include <cstddef>
#include <iostream>
#include <vector>

template <typename K> class Vector {
  private:
    std::vector<K> vec;

  public:
    explicit Vector(std::size_t size) : vec(size) {}
    explicit Vector(const std::vector<K> &_vec) : vec(_vec) {}

    const std::vector<K> &data() const { return vec; }
    std::vector<K> &data() { return vec; }
    std::size_t size() const { return vec.size(); }

    K &operator[](std::size_t t) {
        if (size() <= t) {
            throw std::out_of_range("Vector::operator[]: index out of range");
        }
        return vec[t];
    }

    const K &operator[](std::size_t t) const {
        if (size() <= t) {
            throw std::out_of_range("Vector::operator[]: index out of range");
        }
        return vec[t];
    }

    Vector<K> &operator+=(const Vector<K> &v) {
        DimensionMismatchError::checkVectorSize("operator+=", size(), v.size());
        for (std::size_t i = 0; i < size(); ++i) {
            vec[i] += v.vec[i];
        }
        return *this;
    }

    Vector<K> &operator-=(const Vector<K> &v) {
        DimensionMismatchError::checkVectorSize("operator-=", size(), v.size());
        for (std::size_t i = 0; i < size(); ++i) {
            vec[i] -= v.vec[i];
        }
        return *this;
    }

    Vector<K> &operator*=(const double k) {
        for (std::size_t i = 0; i < size(); ++i) {
            vec[i] *= k;
        }
        return *this;
    }

    Vector add(const Vector &v) const {
        DimensionMismatchError::checkVectorSize("add", size(), v.size());

        Vector result(size());
        for (std::size_t i = 0; i < size(); ++i)
            result.vec[i] = vec[i] + v.vec[i];
        return result;
    }

    Vector sub(const Vector &v) const {
        DimensionMismatchError::checkVectorSize("sub", size(), v.size());

        Vector result(size());
        for (std::size_t i = 0; i < size(); ++i)
            result.vec[i] = vec[i] - v.vec[i];
        return result;
    }

    Vector scl(const double k) const {
        Vector result(size());
        for (std::size_t i = 0; i < size(); ++i)
            result.vec[i] = vec[i] * k;
        return result;
    }

    K dot(const Vector<K> &v) const {
        DimensionMismatchError::checkVectorSize("sub", size(), v.size());
        K result = 0;
        for (std::size_t i = 0; i < size(); ++i)
            result += vec[i] * v[i];
        return result;
    }

    double norm_1() const {
        double result = 0.0;
        for (std::size_t i = 0; i < size(); ++i) {
            result += static_cast<double>(std::abs(vec[i]));
        }
        return result;
    }

    double norm() const {
        double result = 0.0;
        for (std::size_t i = 0; i < size(); ++i) {
            const double t = static_cast<double>(std::abs(vec[i]));
            result += t * t;
        }
        return std::sqrt(result);
    }

    double norm_inf() const {
        double result = 0.0;
        for (std::size_t i = 0; i < size(); ++i) {
            double val = static_cast<double>(std::abs(vec[i]));
            result = std::max(result, val);
        }
        return result;
    }
};

template <typename K> void print_vector(const char *label, const Vector<K> &v) {
    std::cout << label << ": [";
    for (std::size_t i = 0; i < v.size(); ++i) {
        if (i > 0) {
            std::cout << ", ";
        }
        std::cout << v[i];
    }
    std::cout << "]\n";
}

#endif