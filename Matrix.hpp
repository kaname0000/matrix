#ifndef MATRIX_HPP
#define MATRIX_HPP

#include "Exceptions.hpp"
#include <vector>

template <typename K> class Matrix {
  private:
    std::vector<std::vector<K>> data;
};

#endif