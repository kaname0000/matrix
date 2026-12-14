#include "tests.hpp"

void test_linear_combination() {
    {
        Vector<float> e1(std::vector<float>{1.0f, 0.0f, 0.0f});
        Vector<float> e2(std::vector<float>{0.0f, 1.0f, 0.0f});
        Vector<float> e3(std::vector<float>{0.0f, 0.0f, 1.0f});
        std::vector<Vector<float>> u = {e1, e2, e3};
        std::vector<float> coefs = {10.0f, -2.0f, 0.5f};

        Vector<float> res = linear_combination(u, coefs);
        assert_true(res.size() == 3, "test_linear_combination: basis size failed");
        assert_true(approx_equal(res[0], 10.0, 1e-6), "test_linear_combination: basis [0] failed");
        assert_true(approx_equal(res[1], -2.0, 1e-6), "test_linear_combination: basis [1] failed");
        assert_true(approx_equal(res[2], 0.5, 1e-6), "test_linear_combination: basis [2] failed");
    }

    {
        Vector<float> v1(std::vector<float>{1.0f, 2.0f});
        Vector<float> v2(std::vector<float>{3.0f, 4.0f});
        std::vector<Vector<float>> u = {v1, v2};
        std::vector<float> coefs = {2.0f, -1.0f};

        Vector<float> res = linear_combination(u, coefs);
        assert_true(res.size() == 2, "test_linear_combination: general size failed");
        assert_true(approx_equal(res[0], -1.0, 1e-6),
                    "test_linear_combination: general [0] failed");
        assert_true(approx_equal(res[1], 0.0, 1e-6), "test_linear_combination: general [1] failed");
    }

    {
        Vector<float> v1(std::vector<float>{1.0f, 2.0f, 3.0f});
        Vector<float> v2(std::vector<float>{4.0f, 5.0f, 6.0f});
        std::vector<Vector<float>> u = {v1, v2};
        std::vector<float> coefs = {0.0f, 0.0f};

        Vector<float> res = linear_combination(u, coefs);
        assert_true(approx_equal(res[0], 0.0, 1e-6),
                    "test_linear_combination: zero coefs [0] failed");
        assert_true(approx_equal(res[1], 0.0, 1e-6),
                    "test_linear_combination: zero coefs [1] failed");
        assert_true(approx_equal(res[2], 0.0, 1e-6),
                    "test_linear_combination: zero coefs [2] failed");
    }

    {
        bool threw = false;
        Vector<float> v1(std::vector<float>{1.0f, 2.0f});
        Vector<float> v2(std::vector<float>{3.0f, 4.0f});
        std::vector<Vector<float>> u = {v1, v2};
        std::vector<float> coefs = {1.0f};
        try {
            (void)linear_combination(u, coefs);
        } catch (const std::exception &) {
            threw = true;
        }
        assert_true(threw, "test_linear_combination: coefs size mismatch failed");
    }

    {
        bool threw = false;
        Vector<float> v1(std::vector<float>{1.0f, 2.0f});
        Vector<float> v2(std::vector<float>{3.0f, 4.0f, 5.0f});
        std::vector<Vector<float>> u = {v1, v2};
        std::vector<float> coefs = {1.0f, 2.0f};
        try {
            (void)linear_combination(u, coefs);
        } catch (const std::exception &) {
            threw = true;
        }
        assert_true(threw, "test_linear_combination: vector dimension mismatch failed");
    }

    {
        bool threw = false;
        std::vector<Vector<float>> u = {};
        std::vector<float> coefs = {};
        try {
            (void)linear_combination(u, coefs);
        } catch (const std::exception &) {
            threw = true;
        }
        assert_true(threw, "test_linear_combination: empty input failed");
    }

    std::cout << "[OK] test_linear_combination\n";
}