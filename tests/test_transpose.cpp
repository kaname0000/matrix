#include "tests.hpp"
#include <cstddef>
#include <vector>

void test_matrix_transpose() {
    // Non-square matrix transpose (2x3 -> 3x2)
    {
        Matrix<float> m(std::vector<std::vector<float>>{
            {1.0f, 2.0f, 3.0f},
            {4.0f, -5.0f, 6.0f},
        });
        Matrix<float> result = m.transpose();

        assert_true(result.rows() == 3 && result.cols() == 2,
                    "test_matrix_transpose: 2x3 to 3x2 shape failed");
        assert_true(approx_equal(result[0][0], 1.0, 1e-6), "test_matrix_transpose: [0][0] failed");
        assert_true(approx_equal(result[0][1], 4.0, 1e-6), "test_matrix_transpose: [0][1] failed");
        assert_true(approx_equal(result[1][0], 2.0, 1e-6), "test_matrix_transpose: [1][0] failed");
        assert_true(approx_equal(result[1][1], -5.0, 1e-6), "test_matrix_transpose: [1][1] failed");
        assert_true(approx_equal(result[2][0], 3.0, 1e-6), "test_matrix_transpose: [2][0] failed");
        assert_true(approx_equal(result[2][1], 6.0, 1e-6), "test_matrix_transpose: [2][1] failed");
    }

    // Square matrix transpose and double transpose ((A^T)^T == A)
    {
        Matrix<float> m(std::vector<std::vector<float>>{
            {1.0f, 2.0f, 3.0f},
            {4.0f, 5.0f, 6.0f},
            {7.0f, 8.0f, 9.0f},
        });
        Matrix<float> result = m.transpose().transpose();

        assert_true(result.rows() == m.rows() && result.cols() == m.cols(),
                    "test_matrix_transpose: double transpose shape failed");
        for (std::size_t r = 0; r < m.rows(); ++r) {
            for (std::size_t c = 0; c < m.cols(); ++c) {
                assert_true(approx_equal(result[r][c], m[r][c], 1e-6),
                            "test_matrix_transpose: double transpose value failed");
            }
        }
    }

    // Degenerate dimensions: 2x0 -> 0x2
    {
        Matrix<float> m(2, 0, 0.0f);
        Matrix<float> result = m.transpose();

        assert_true(result.rows() == 0 && result.cols() == 2,
                    "test_matrix_transpose: 2x0 to 0x2 shape failed");
    }

    // Degenerate dimensions: 0x3 -> 3x0
    {
        Matrix<float> m(0, 3, 0.0f);
        Matrix<float> result = m.transpose();

        assert_true(result.rows() == 3 && result.cols() == 0,
                    "test_matrix_transpose: 0x3 to 3x0 shape failed");
    }

    // Degenerate dimensions: 0x0 -> 0x0
    {
        Matrix<float> m(0, 0, 0.0f);
        Matrix<float> result = m.transpose();

        assert_true(result.rows() == 0 && result.cols() == 0,
                    "test_matrix_transpose: 0x0 to 0x0 shape failed");
    }

    std::cout << "[OK] test_matrix_transpose\n";
}