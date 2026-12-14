#include "Vector.hpp"

template <typename K> Vector<K> operator+(Vector<K> u, const Vector<K> &v) { return u.add(v); }

template <typename K> Vector<K> operator-(Vector<K> u, const Vector<K> &v) { return u.sub(v); }

template <typename K> Vector<K> operator*(Vector<K> u, const double k) { return u.scl(k); }

template <typename K>
Vector<K> linear_combination(const std::vector<Vector<K>> &vectors, const std::vector<K> &coefs) {
    if (vectors.size() != coefs.size() || vectors.empty()) {
        throw std::invalid_argument(
            "linear_combination: vectors and coefficients must be non-empty and equal size");
    }

    const std::size_t dim = vectors[0].size();
    for (std::size_t i = 1; i < vectors.size(); ++i) {
        DimensionMismatchError::checkVectorSize("linear_combination", dim, vectors[i].size());
    }

    Vector<K> result(dim);
    for (std::size_t v = 0; v < vectors.size(); ++v) {
        for (std::size_t i = 0; i < dim; ++i) {
            result[i] += coefs[v] * vectors[v][i];
        }
    }
    return result;
}

template <typename K> Vector<K> lerp(const Vector<K> &u, const Vector<K> &v, double t) {
    if (t < 0.0f || t > 1.0f) {
        throw std::invalid_argument("lerp: t must be in [0, 1]");
    }
    Vector<K> result = u * (1 - t) + v * t;
    return result;
}

template <typename K> double angle_cos(const Vector<K> &u, const Vector<K> &v) {
    DimensionMismatchError::checkVectorSize("angle_cos", u.size(), v.size());
    double b = u.norm() * v.norm();
    if (b == 0.0)
        return 0.0;
    K a = u.dot(v);
    return a / b;
}

template <typename K> Vector<K> cross_product(const Vector<K> &u, const Vector<K> &v) {
    if (u.size() != 3 || v.size() != 3)
        throw std::invalid_argument("cross_product: vector size is invalid");
    Vector<K> result(3);
    for (int i = 0; i < 3; i++) {
        result[i] = u[(i + 1) % 3] * v[(i + 2) % 3] - v[(i + 1) % 3] * u[(i + 2) % 3];
    }
    // result[0] = u[1] * v[2] - v[1] * u[2];
    // result[1] = u[2] * v[0] - v[2] * u[0];
    // result[2] = u[0] * v[1] - v[0] * u[1];
    return result;
}