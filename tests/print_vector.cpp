#include "tests.hpp"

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