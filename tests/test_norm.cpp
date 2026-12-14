#include "tests.hpp"

void test_norms() {
    {
        Vector<float> v(std::vector<float>{-3.0f, 4.0f});
        assert_true(approx_equal(v.norm_1(), 7.0, 1e-6), "test_norms: norm_1 failed");
        assert_true(approx_equal(v.norm(), 5.0, 1e-6), "test_norms: norm (L2) failed");
        assert_true(approx_equal(v.norm_inf(), 4.0, 1e-6), "test_norms: norm_inf failed");
    }

    {
        Vector<float> v(std::vector<float>{1.0f, -2.0f, 2.0f});
        assert_true(approx_equal(v.norm_1(), 5.0, 1e-6), "test_norms: 3d norm_1 failed");
        assert_true(approx_equal(v.norm(), 3.0, 1e-6), "test_norms: 3d norm (L2) failed");
        assert_true(approx_equal(v.norm_inf(), 2.0, 1e-6), "test_norms: 3d norm_inf failed");
    }

    {
        Vector<float> zero(std::vector<float>{0.0f, 0.0f, 0.0f});
        assert_true(approx_equal(zero.norm_1(), 0.0, 1e-6), "test_norms: zero norm_1 failed");
        assert_true(approx_equal(zero.norm(), 0.0, 1e-6), "test_norms: zero norm (L2) failed");
        assert_true(approx_equal(zero.norm_inf(), 0.0, 1e-6), "test_norms: zero norm_inf failed");
    }

    {
        Vector<float> v(std::vector<float>{-7.5f});
        assert_true(approx_equal(v.norm_1(), 7.5, 1e-6), "test_norms: 1d norm_1 failed");
        assert_true(approx_equal(v.norm(), 7.5, 1e-6), "test_norms: 1d norm (L2) failed");
        assert_true(approx_equal(v.norm_inf(), 7.5, 1e-6), "test_norms: 1d norm_inf failed");
    }

    {
        Vector<float> v(std::vector<float>{-1.0f, 5.0f, -5.0f, 3.0f});
        assert_true(approx_equal(v.norm_1(), 14.0, 1e-6), "test_norms: tie norm_1 failed");
        assert_true(approx_equal(v.norm(), std::sqrt(60.0), 1e-6),
                    "test_norms: tie norm (L2) failed");
        assert_true(approx_equal(v.norm_inf(), 5.0, 1e-6), "test_norms: tie norm_inf failed");
    }

    std::cout << "[OK] test_norms\n";
}