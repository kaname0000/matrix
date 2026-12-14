#include "tests.hpp"

void test_dot() {
    {
        Vector<float> u(std::vector<float>{1.0f, 2.0f, 3.0f});
        Vector<float> v(std::vector<float>{4.0f, -5.0f, 6.0f});
        double res = u.dot(v);
        assert_true(approx_equal(res, 12.0, 1e-6), "test_dot: general failed");
    }

    {
        Vector<float> u(std::vector<float>{1.0f, 0.0f, 0.0f});
        Vector<float> v(std::vector<float>{0.0f, 1.0f, 0.0f});
        double res = u.dot(v);
        assert_true(approx_equal(res, 0.0, 1e-6), "test_dot: orthogonal failed");
    }

    {
        Vector<float> u(std::vector<float>{2.0f, -3.0f});
        Vector<float> v(std::vector<float>{-4.0f, 1.0f});
        double res = u.dot(v);
        assert_true(approx_equal(res, -11.0, 1e-6), "test_dot: negative result failed");
    }

    {
        Vector<float> u(std::vector<float>{0.0f, 0.0f, 0.0f});
        Vector<float> v(std::vector<float>{1.0f, 2.0f, 3.0f});
        double res = u.dot(v);
        assert_true(approx_equal(res, 0.0, 1e-6), "test_dot: zero vector failed");
    }

    {
        Vector<float> u(std::vector<float>{3.0f, 4.0f});
        double res = u.dot(u);
        assert_true(approx_equal(res, 25.0, 1e-6), "test_dot: self dot failed");
    }

    {
        bool threw = false;
        Vector<float> u(std::vector<float>{1.0f, 2.0f});
        Vector<float> v(std::vector<float>{1.0f, 2.0f, 3.0f});
        try {
            (void)u.dot(v);
        } catch (const DimensionMismatchError &) {
            threw = true;
        }
        assert_true(threw, "test_dot: dimension mismatch failed");
    }

    std::cout << "[OK] test_dot\n";
}