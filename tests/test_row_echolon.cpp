#include "tests.hpp"
#include <cstddef>
#include <vector>

void test_matrix_row_echelon() {
    // General matrix row echelon form (3x4)
    {
        Matrix<float> m(std::vector<std::vector<float>>{
            {2.0f, 1.0f, -1.0f, 8.0f},
            {-3.0f, -1.0f, 2.0f, -11.0f},
            {-2.0f, 1.0f, 2.0f, -3.0f},
        });
        Matrix<float> result = m.row_echelon();

        assert_true(result.rows() == 3 && result.cols() == 4,
                    "test_matrix_row_echelon: 3x4 shape failed");
        assert_true(approx_equal(result[0][0], 1.0, 1e-5),
                    "test_matrix_row_echelon: [0][0] failed");
        assert_true(approx_equal(result[0][1], 0.5, 1e-5),
                    "test_matrix_row_echelon: [0][1] failed");
        assert_true(approx_equal(result[0][2], -0.5, 1e-5),
                    "test_matrix_row_echelon: [0][2] failed");
        assert_true(approx_equal(result[0][3], 4.0, 1e-5),
                    "test_matrix_row_echelon: [0][3] failed");

        assert_true(approx_equal(result[1][0], 0.0, 1e-5),
                    "test_matrix_row_echelon: [1][0] failed");
        assert_true(approx_equal(result[1][1], 1.0, 1e-5),
                    "test_matrix_row_echelon: [1][1] failed");
        assert_true(approx_equal(result[1][2], 1.0, 1e-5),
                    "test_matrix_row_echelon: [1][2] failed");
        assert_true(approx_equal(result[1][3], 2.0, 1e-5),
                    "test_matrix_row_echelon: [1][3] failed");

        assert_true(approx_equal(result[2][0], 0.0, 1e-5),
                    "test_matrix_row_echelon: [2][0] failed");
        assert_true(approx_equal(result[2][1], 0.0, 1e-5),
                    "test_matrix_row_echelon: [2][1] failed");
        assert_true(approx_equal(result[2][2], 1.0, 1e-5),
                    "test_matrix_row_echelon: [2][2] failed");
        assert_true(approx_equal(result[2][3], -1.0, 1e-5),
                    "test_matrix_row_echelon: [2][3] failed");
    }

    // Row swap when top-left pivot entry is zero
    {
        Matrix<float> m(std::vector<std::vector<float>>{
            {0.0f, 2.0f, 1.0f},
            {1.0f, -1.0f, 3.0f},
            {2.0f, 0.0f, 4.0f},
        });
        Matrix<float> result = m.row_echelon();

        assert_true(approx_equal(result[0][0], 1.0, 1e-5),
                    "test_matrix_row_echelon: swap [0][0] failed");
        assert_true(approx_equal(result[1][0], 0.0, 1e-5),
                    "test_matrix_row_echelon: swap [1][0] failed");
        assert_true(approx_equal(result[1][1], 1.0, 1e-5),
                    "test_matrix_row_echelon: swap [1][1] failed");
        assert_true(approx_equal(result[2][0], 0.0, 1e-5) && approx_equal(result[2][1], 0.0, 1e-5),
                    "test_matrix_row_echelon: swap lower zeros failed");
    }

    // Rank-deficient matrix with zero rows pushed to bottom
    {
        Matrix<float> m(std::vector<std::vector<float>>{
            {1.0f, 2.0f, 3.0f},
            {2.0f, 4.0f, 6.0f},
            {3.0f, 6.0f, 9.0f},
        });
        Matrix<float> result = m.row_echelon();

        assert_true(approx_equal(result[0][0], 1.0, 1e-5) &&
                        approx_equal(result[0][1], 2.0, 1e-5) &&
                        approx_equal(result[0][2], 3.0, 1e-5),
                    "test_matrix_row_echelon: rank-1 pivot row failed");
        for (std::size_t r = 1; r < result.rows(); ++r) {
            for (std::size_t c = 0; c < result.cols(); ++c) {
                assert_true(approx_equal(result[r][c], 0.0, 1e-5),
                            "test_matrix_row_echelon: rank-1 zero row failed");
            }
        }
    }

    // Zero matrix stays zero
    {
        Matrix<float> zero(2, 3, 0.0f);
        Matrix<float> result = zero.row_echelon();

        assert_true(result.rows() == 2 && result.cols() == 3,
                    "test_matrix_row_echelon: zero shape failed");
        for (std::size_t r = 0; r < result.rows(); ++r) {
            for (std::size_t c = 0; c < result.cols(); ++c) {
                assert_true(approx_equal(result[r][c], 0.0, 1e-5),
                            "test_matrix_row_echelon: zero value failed");
            }
        }
    }

    // Degenerate dimensions (0x3 and 3x0)
    {
        Matrix<float> empty_rows(0, 3, 0.0f);
        Matrix<float> r1 = empty_rows.row_echelon();
        assert_true(r1.rows() == 0 && r1.cols() == 3, "test_matrix_row_echelon: 0x3 shape failed");

        Matrix<float> empty_cols(3, 0, 0.0f);
        Matrix<float> r2 = empty_cols.row_echelon();
        assert_true(r2.rows() == 3 && r2.cols() == 0, "test_matrix_row_echelon: 3x0 shape failed");
    }

    std::cout << "[OK] test_matrix_row_echelon\n";
}