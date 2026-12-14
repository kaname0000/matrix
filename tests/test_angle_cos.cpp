#include "tests.hpp"

void test_angle_cos() {
    {
        Vector<float> u(std::vector<float>{1.0f, 2.0f, 3.0f});
        Vector<float> v(std::vector<float>{2.0f, 4.0f, 6.0f});
        double res = angle_cos(u, v);
        assert_true(approx_equal(res, 1.0, 1e-6), "test_angle_cos: same direction failed");
    }

    {
        Vector<float> u(std::vector<float>{1.0f, 0.0f});
        Vector<float> v(std::vector<float>{0.0f, 1.0f});
        double res = angle_cos(u, v);
        assert_true(approx_equal(res, 0.0, 1e-6), "test_angle_cos: orthogonal failed");
    }

    {
        Vector<float> u(std::vector<float>{1.0f, 2.0f});
        Vector<float> v(std::vector<float>{-2.0f, -4.0f});
        double res = angle_cos(u, v);
        assert_true(approx_equal(res, -1.0, 1e-6), "test_angle_cos: opposite direction failed");
    }

    {
        Vector<float> u(std::vector<float>{1.0f, 0.0f});
        Vector<float> v(std::vector<float>{1.0f, 1.0f});
        double expected = 1.0 / std::sqrt(2.0);
        double res = angle_cos(u, v);
        assert_true(approx_equal(res, expected, 1e-6), "test_angle_cos: 45 deg failed");
    }

    {
        Vector<float> u(std::vector<float>{0.0f, 0.0f});
        Vector<float> v(std::vector<float>{1.0f, 2.0f});
        double res = angle_cos(u, v);
        assert_true(approx_equal(res, 0.0, 1e-6), "test_angle_cos: zero vector failed");
    }

    {
        bool threw = false;
        Vector<float> u(std::vector<float>{1.0f, 2.0f});
        Vector<float> v(std::vector<float>{1.0f, 2.0f, 3.0f});
        try {
            (void)angle_cos(u, v);
        } catch (const DimensionMismatchError &) {
            threw = true;
        }
        assert_true(threw, "test_angle_cos: dimension mismatch exception failed");
    }

    std::cout << "[OK] test_angle_cos\n";
}