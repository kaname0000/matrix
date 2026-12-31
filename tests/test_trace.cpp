#include "tests.hpp"
#include <cstddef>
#include <stdexcept>
#include <vector>

void test_matrix_trace() {
    // General square matrix trace (3x3)
    {
        Matrix<float> m(std::vector<std::vector<float>>{
            {1.0f, 2.0f, 3.0f},
            {4.0f, -5.0f, 6.0f},
            {7.0f, 8.0f, 9.5f},
        });
        // 1.0 + (-5.0) + 9.5 = 5.5
        float result = m.trace();

        assert_true(approx_equal(result, 5.5, 1e-6), "test_matrix_trace: 3x3 trace failed");
    }

    // 1x1 square matrix trace
    {
        Matrix<float> m(1, 1, -4.25f);
        float result = m.trace();

        assert_true(approx_equal(result, -4.25, 1e-6), "test_matrix_trace: 1x1 trace failed");
    }

    // Zero square matrix trace
    {
        Matrix<float> zero(3, 3, 0.0f);
        float result = zero.trace();

        assert_true(approx_equal(result, 0.0, 1e-6), "test_matrix_trace: zero matrix failed");
    }

    // Degenerate 0x0 square matrix trace
    {
        Matrix<float> empty(0, 0, 0.0f);
        float result = empty.trace();

        assert_true(approx_equal(result, 0.0, 1e-6), "test_matrix_trace: 0x0 matrix failed");
    }

    // Throw on non-square matrix (rows != cols)
    {
        bool threw = false;
        Matrix<float> m(std::vector<std::vector<float>>{
            {1.0f, 2.0f, 3.0f},
            {4.0f, 5.0f, 6.0f},
        });
        try {
            (void)m.trace();
        } catch (const DimensionMismatchError &) {
            threw = true;
        }
        assert_true(threw, "test_matrix_trace: non-square mismatch failed");
    }

    // Throw on degenerate non-square matrix (0x3)
    {
        bool threw = false;
        Matrix<float> m(0, 3, 0.0f);
        try {
            (void)m.trace();
        } catch (const DimensionMismatchError &) {
            threw = true;
        }
        assert_true(threw, "test_matrix_trace: 0x3 non-square mismatch failed");
    }

    std::cout << "[OK] test_matrix_trace\n";
}