#include "tests.hpp"

void test_cross_product() {
    {
        Vector<float> u(std::vector<float>{1.0f, 0.0f, 0.0f});
        Vector<float> v(std::vector<float>{0.0f, 1.0f, 0.0f});
        Vector<float> res = cross_product(u, v);
        assert_true(res.size() == 3, "test_cross_product: x cross y size failed");
        assert_true(approx_equal(res[0], 0.0, 1e-6), "test_cross_product: x cross y [0] failed");
        assert_true(approx_equal(res[1], 0.0, 1e-6), "test_cross_product: x cross y [1] failed");
        assert_true(approx_equal(res[2], 1.0, 1e-6), "test_cross_product: x cross y [2] failed");
    }

    {
        Vector<float> u(std::vector<float>{0.0f, 1.0f, 0.0f});
        Vector<float> v(std::vector<float>{1.0f, 0.0f, 0.0f});
        Vector<float> res = cross_product(u, v);
        assert_true(res.size() == 3, "test_cross_product: y cross x size failed");
        assert_true(approx_equal(res[0], 0.0, 1e-6), "test_cross_product: y cross x [0] failed");
        assert_true(approx_equal(res[1], 0.0, 1e-6), "test_cross_product: y cross x [1] failed");
        assert_true(approx_equal(res[2], -1.0, 1e-6), "test_cross_product: y cross x [2] failed");
    }

    {
        Vector<float> u(std::vector<float>{1.0f, 2.0f, 3.0f});
        Vector<float> v(std::vector<float>{4.0f, 5.0f, 6.0f});
        Vector<float> res = cross_product(u, v);
        assert_true(res.size() == 3, "test_cross_product: general size failed");
        assert_true(approx_equal(res[0], -3.0, 1e-6), "test_cross_product: general [0] failed");
        assert_true(approx_equal(res[1], 6.0, 1e-6), "test_cross_product: general [1] failed");
        assert_true(approx_equal(res[2], -3.0, 1e-6), "test_cross_product: general [2] failed");
        assert_true(approx_equal(u.dot(res), 0.0, 1e-6),
                    "test_cross_product: orthogonal to u failed");
        assert_true(approx_equal(v.dot(res), 0.0, 1e-6),
                    "test_cross_product: orthogonal to v failed");
    }

    {
        Vector<float> u(std::vector<float>{2.0f, -1.0f, 3.0f});
        Vector<float> v(std::vector<float>{-6.0f, 3.0f, -9.0f});
        Vector<float> res = cross_product(u, v);
        assert_true(approx_equal(res[0], 0.0, 1e-6), "test_cross_product: parallel [0] failed");
        assert_true(approx_equal(res[1], 0.0, 1e-6), "test_cross_product: parallel [1] failed");
        assert_true(approx_equal(res[2], 0.0, 1e-6), "test_cross_product: parallel [2] failed");
    }

    {
        bool threw = false;
        Vector<float> u(std::vector<float>{1.0f, 2.0f});
        Vector<float> v(std::vector<float>{1.0f, 2.0f, 3.0f});
        try {
            (void)cross_product(u, v);
        } catch (const std::exception &) {
            threw = true;
        }
        assert_true(threw, "test_cross_product: size mismatch exception failed");
    }

    {
        bool threw = false;
        Vector<float> u(std::vector<float>{1.0f, 2.0f});
        Vector<float> v(std::vector<float>{3.0f, 4.0f});
        try {
            (void)cross_product(u, v);
        } catch (const std::exception &) {
            threw = true;
        }
        assert_true(threw, "test_cross_product: non-3d size exception failed");
    }

    std::cout << "[OK] test_cross_product\n";
}