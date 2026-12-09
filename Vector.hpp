#ifndef VECTOR_HPP
#define VECTOR_HPP

#include "Exceptions.hpp"
#include <cstddef>
#include <vector>
#include <iostream>

template <typename K>
class Vector
{
private:
    std::vector<K> vec;

public:
    explicit Vector(std::size_t size) : vec(size) {}
    explicit Vector(const std::vector<K>& _vec) : vec(_vec) {}

    const std::vector<K>& data() const { return vec; }
    std::vector<K>& data() { return vec; }
    std::size_t size() const { return vec.size(); }

    Vector add(const Vector& u) const
    {
        if (size() != u.size())
            throw DimensionMismatchError::vectorSize("add", size(), u.size());

        Vector result(size());
        for (std::size_t i = 0; i < size(); ++i)
            result.vec[i] = vec[i] + u.vec[i];
        return result;
    }
};

#endif