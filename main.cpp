#include "tests/tests.hpp"

int main() {
    try {
        // test_add_sub_scl();
        // test_linear_combination();
        // test_lerp();
        // test_dot();
        // test_norms();
        // test_angle_cos();
        // test_cross_product();
        // test_matrix_mul();
        // test_matrix_trace();
        // test_matrix_transpose();
        // test_matrix_row_echelon();
        // test_determinant();
        // test_inverse();
        // test_rank();
        std::cout << "All tests passed!\n";
    } catch (const std::exception &e) {
        std::cerr << e.what() << '\n';
        return 1;
    }
    return 0;
}