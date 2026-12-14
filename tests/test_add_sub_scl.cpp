#include "tests.hpp"

void test_add_sub_scl() {
    {
        Vector<float> a(std::vector<float>{1.0f, 2.0f, 3.0f});
        Vector<float> b(std::vector<float>{4.0f, -1.0f, 0.5f});
        Vector<float> c = a.add(b);
        assert_true(c.size() == 3, "test_add_sub_scl: add size failed");
        assert_true(approx_equal(c[0], 5.0, 1e-6), "test_add_sub_scl: add [0] failed");
        assert_true(approx_equal(c[1], 1.0, 1e-6), "test_add_sub_scl: add [1] failed");
        assert_true(approx_equal(c[2], 3.5, 1e-6), "test_add_sub_scl: add [2] failed");
    }

    {
        Vector<float> a(std::vector<float>{5.0f, 2.0f, -3.0f});
        Vector<float> b(std::vector<float>{2.0f, 4.0f, -1.0f});
        Vector<float> d = a.sub(b);
        assert_true(d.size() == 3, "test_add_sub_scl: sub size failed");
        assert_true(approx_equal(d[0], 3.0, 1e-6), "test_add_sub_scl: sub [0] failed");
        assert_true(approx_equal(d[1], -2.0, 1e-6), "test_add_sub_scl: sub [1] failed");
        assert_true(approx_equal(d[2], -2.0, 1e-6), "test_add_sub_scl: sub [2] failed");
    }

    {
        Vector<float> a(std::vector<float>{1.0f, -2.0f, 3.0f});
        Vector<float> e1 = a.scl(2.5f);
        assert_true(e1.size() == 3, "test_add_sub_scl: scl size failed");
        assert_true(approx_equal(e1[0], 2.5, 1e-6), "test_add_sub_scl: scl [0] failed");
        assert_true(approx_equal(e1[1], -5.0, 1e-6), "test_add_sub_scl: scl [1] failed");
        assert_true(approx_equal(e1[2], 7.5, 1e-6), "test_add_sub_scl: scl [2] failed");

        Vector<float> e2 = a.scl(0.0f);
        assert_true(approx_equal(e2[0], 0.0, 1e-6), "test_add_sub_scl: scl zero [0] failed");
        assert_true(approx_equal(e2[1], 0.0, 1e-6), "test_add_sub_scl: scl zero [1] failed");
        assert_true(approx_equal(e2[2], 0.0, 1e-6), "test_add_sub_scl: scl zero [2] failed");
    }

    {
        bool threw = false;
        Vector<float> a(std::vector<float>{1.0f, 2.0f});
        Vector<float> b(std::vector<float>{1.0f, 2.0f, 3.0f});
        try {
            (void)a.add(b);
        } catch (const DimensionMismatchError &) {
            threw = true;
        }
        assert_true(threw, "test_add_sub_scl: add dimension mismatch failed");
    }

    {
        bool threw = false;
        Vector<float> a(std::vector<float>{1.0f, 2.0f});
        Vector<float> b(std::vector<float>{1.0f, 2.0f, 3.0f});
        try {
            (void)a.sub(b);
        } catch (const DimensionMismatchError &) {
            threw = true;
        }
        assert_true(threw, "test_add_sub_scl: sub dimension mismatch failed");
    }

    std::cout << "[OK] test_add_sub_scl\n";
}
