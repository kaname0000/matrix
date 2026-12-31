#include "tests.hpp"
#include <cstddef>
#include <stdexcept>
#include <vector>

void test_matrix_mul() {
    // Read/write via 2D [] and verify dimensions
    {
        Matrix<float> m(2, 3, 0.0f);
        assert_true(m.rows() == 2 && m.cols() == 3, "test_matrix_mul: shape failed");

        m[0][0] = 1.0f;
        m[0][1] = 2.0f;
        m[0][2] = -1.0f;
        m[1][0] = 0.0f;
        m[1][1] = 3.0f;
        m[1][2] = 4.0f;

        assert_true(approx_equal(m[0][0], 1.0, 1e-6), "test_matrix_mul: [0][0] failed");
        assert_true(approx_equal(m[0][2], -1.0, 1e-6), "test_matrix_mul: [0][2] failed");
        assert_true(approx_equal(m[1][2], 4.0, 1e-6), "test_matrix_mul: [1][2] failed");
    }

    // Throw on out-of-range row index in operator[]
    {
        bool threw = false;
        Matrix<float> m(2, 3, 0.0f);
        try {
            (void)m[2];
        } catch (const std::exception &) {
            threw = true;
        }
        assert_true(threw, "test_matrix_mul: out of bounds row failed");
    }

    // mul_vec: identity matrix * vector
    {
        Matrix<float> id(std::vector<std::vector<float>>{
            {1.0f, 0.0f, 0.0f},
            {0.0f, 1.0f, 0.0f},
            {0.0f, 0.0f, 1.0f},
        });
        Vector<float> v(std::vector<float>{2.0f, -3.5f, 4.0f});
        Vector<float> result = id.mul_vec(v);

        assert_true(result.size() == 3, "test_matrix_mul: mul_vec identity size failed");
        assert_true(approx_equal(result[0], 2.0, 1e-6),
                    "test_matrix_mul: mul_vec identity [0] failed");
        assert_true(approx_equal(result[1], -3.5, 1e-6),
                    "test_matrix_mul: mul_vec identity [1] failed");
        assert_true(approx_equal(result[2], 4.0, 1e-6),
                    "test_matrix_mul: mul_vec identity [2] failed");
    }

    // mul_vec: general matrix * vector (2x3 * 3 -> 2)
    {
        Matrix<float> m(std::vector<std::vector<float>>{
            {1.0f, 2.0f, -1.0f},
            {0.0f, 3.0f, 4.0f},
        });
        Vector<float> v(std::vector<float>{2.0f, 1.0f, 3.0f});
        Vector<float> result = m.mul_vec(v);

        assert_true(result.size() == 2, "test_matrix_mul: mul_vec general size failed");
        assert_true(approx_equal(result[0], 1.0, 1e-6),
                    "test_matrix_mul: mul_vec general [0] failed");
        assert_true(approx_equal(result[1], 15.0, 1e-6),
                    "test_matrix_mul: mul_vec general [1] failed");
    }

    // mul_vec: throw on dimension mismatch (m.cols() != v.size())
    {
        bool threw = false;
        Matrix<float> m(std::vector<std::vector<float>>{
            {1.0f, 2.0f, 3.0f},
            {4.0f, 5.0f, 6.0f},
        });
        Vector<float> v(std::vector<float>{1.0f, 2.0f});
        try {
            (void)m.mul_vec(v);
        } catch (const std::exception &) {
            threw = true;
        }
        assert_true(threw, "test_matrix_mul: mul_vec dimension mismatch failed");
    }

    // mul_vec: throw when matrix has 0 cols and vector is non-empty
    {
        bool threw = false;
        Matrix<float> m(2, 0, 0.0f);
        Vector<float> v(std::vector<float>{1.0f});
        try {
            (void)m.mul_vec(v);
        } catch (const std::exception &) {
            threw = true;
        }
        assert_true(threw, "test_matrix_mul: mul_vec zero-col mismatch failed");
    }

    // mul_mat: general matrix * matrix (2x3 * 3x2 -> 2x2)
    {
        Matrix<float> a(std::vector<std::vector<float>>{
            {1.0f, 2.0f, 3.0f},
            {4.0f, 5.0f, 6.0f},
        });
        Matrix<float> b(std::vector<std::vector<float>>{
            {7.0f, 8.0f},
            {9.0f, 10.0f},
            {11.0f, 12.0f},
        });
        Matrix<float> result = a.mul_mat(b);

        assert_true(result.rows() == 2 && result.cols() == 2,
                    "test_matrix_mul: mul_mat general shape failed");
        assert_true(approx_equal(result[0][0], 58.0, 1e-6),
                    "test_matrix_mul: mul_mat [0][0] failed");
        assert_true(approx_equal(result[0][1], 64.0, 1e-6),
                    "test_matrix_mul: mul_mat [0][1] failed");
        assert_true(approx_equal(result[1][0], 139.0, 1e-6),
                    "test_matrix_mul: mul_mat [1][0] failed");
        assert_true(approx_equal(result[1][1], 154.0, 1e-6),
                    "test_matrix_mul: mul_mat [1][1] failed");
    }

    // mul_mat: verify non-commutativity (A * B != B * A)
    {
        Matrix<float> a(std::vector<std::vector<float>>{
            {1.0f, 2.0f},
            {0.0f, 1.0f},
        });
        Matrix<float> b(std::vector<std::vector<float>>{
            {1.0f, 0.0f},
            {3.0f, 1.0f},
        });
        Matrix<float> ab = a.mul_mat(b);
        Matrix<float> ba = b.mul_mat(a);

        assert_true(approx_equal(ab[0][0], 7.0, 1e-6) && approx_equal(ba[0][0], 1.0, 1e-6),
                    "test_matrix_mul: mul_mat non-commutative [0][0] failed");
        assert_true(approx_equal(ab[1][1], 1.0, 1e-6) && approx_equal(ba[1][1], 7.0, 1e-6),
                    "test_matrix_mul: mul_mat non-commutative [1][1] failed");
    }

    // mul_mat: throw on dimension mismatch (a.cols() != b.rows())
    {
        bool threw = false;
        Matrix<float> a(std::vector<std::vector<float>>{
            {1.0f, 2.0f},
            {3.0f, 4.0f},
        });
        Matrix<float> b(std::vector<std::vector<float>>{
            {1.0f, 2.0f},
            {3.0f, 4.0f},
            {5.0f, 6.0f},
        });
        try {
            (void)a.mul_mat(b);
        } catch (const std::exception &) {
            threw = true;
        }
        assert_true(threw, "test_matrix_mul: mul_mat dimension mismatch failed");
    }

    // mul_mat: throw on mismatch with non-square matrices (2x4 * 3x2)
    {
        bool threw = false;
        Matrix<float> a(2, 4, 1.0f);
        Matrix<float> b(3, 2, 1.0f);
        try {
            (void)a.mul_mat(b);
        } catch (const std::exception &) {
            threw = true;
        }
        assert_true(threw, "test_matrix_mul: mul_mat non-square mismatch failed");
    }

    // mul_mat: throw on mismatch with degenerate inner dimensions (2x0 * 1x3)
    {
        bool threw = false;
        Matrix<float> a(2, 0, 0.0f);
        Matrix<float> b(1, 3, 0.0f);
        try {
            (void)a.mul_mat(b);
        } catch (const std::exception &) {
            threw = true;
        }
        assert_true(threw, "test_matrix_mul: mul_mat degenerate mismatch failed");
    }

    // mul_mat: degenerate inner dimension (2x0 * 0x3 -> 2x3 zero matrix)
    {
        Matrix<float> a(2, 0, 0.0f);
        Matrix<float> b(0, 3, 0.0f);
        Matrix<float> result = a.mul_mat(b);

        assert_true(result.rows() == 2 && result.cols() == 3,
                    "test_matrix_mul: mul_mat zero-inner shape failed");
        for (std::size_t r = 0; r < result.rows(); ++r) {
            for (std::size_t c = 0; c < result.cols(); ++c) {
                assert_true(approx_equal(result[r][c], 0.0, 1e-6),
                            "test_matrix_mul: mul_mat zero-inner value failed");
            }
        }
    }

    std::cout << "[OK] test_matrix_mul\n";
}