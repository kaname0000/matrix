#include "tests.hpp"

void test_lerp() {
    {
        Vector<float> u(std::vector<float>{0.0f, 10.0f});
        Vector<float> v(std::vector<float>{10.0f, 0.0f});
        Vector<float> res = lerp(u, v, 0.0f);
        assert_true(res.size() == 2, "test_lerp: t=0 size failed");
        assert_true(approx_equal(res[0], 0.0, 1e-6), "test_lerp: t=0 [0] failed");
        assert_true(approx_equal(res[1], 10.0, 1e-6), "test_lerp: t=0 [1] failed");
    }

    {
        Vector<float> u(std::vector<float>{0.0f, 10.0f});
        Vector<float> v(std::vector<float>{10.0f, 0.0f});
        Vector<float> res = lerp(u, v, 1.0f);
        assert_true(res.size() == 2, "test_lerp: t=1 size failed");
        assert_true(approx_equal(res[0], 10.0, 1e-6), "test_lerp: t=1 [0] failed");
        assert_true(approx_equal(res[1], 0.0, 1e-6), "test_lerp: t=1 [1] failed");
    }

    {
        Vector<float> u(std::vector<float>{2.0f, 4.0f, -6.0f});
        Vector<float> v(std::vector<float>{6.0f, 0.0f, 2.0f});
        Vector<float> res = lerp(u, v, 0.25f);
        assert_true(res.size() == 3, "test_lerp: t=0.25 size failed");
        assert_true(approx_equal(res[0], 3.0, 1e-6), "test_lerp: t=0.25 [0] failed");
        assert_true(approx_equal(res[1], 3.0, 1e-6), "test_lerp: t=0.25 [1] failed");
        assert_true(approx_equal(res[2], -4.0, 1e-6), "test_lerp: t=0.25 [2] failed");
    }

    {
        bool threw = false;
        Vector<float> u(std::vector<float>{1.0f, 2.0f});
        Vector<float> v(std::vector<float>{3.0f, 4.0f, 5.0f});
        try {
            (void)lerp(u, v, 0.5f);
        } catch (const DimensionMismatchError &) {
            threw = true;
        }
        assert_true(threw, "test_lerp: dimension mismatch failed");
    }

    {
        bool threw_low = false;
        bool threw_high = false;
        Vector<float> u(std::vector<float>{1.0f, 2.0f});
        Vector<float> v(std::vector<float>{3.0f, 4.0f});
        try {
            (void)lerp(u, v, -0.1f);
        } catch (const std::invalid_argument &) {
            threw_low = true;
        }
        try {
            (void)lerp(u, v, 1.1f);
        } catch (const std::invalid_argument &) {
            threw_high = true;
        }
        assert_true(threw_low, "test_lerp: t < 0 exception failed");
        assert_true(threw_high, "test_lerp: t > 1 exception failed");
    }

    std::cout << "[OK] test_lerp\n";
}