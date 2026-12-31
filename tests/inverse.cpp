#include "tests.hpp"

void test_inverse() {
    auto approx_eq = [](double a, double b, double eps = 1e-9) { return std::fabs(a - b) <= eps; };

    Matrix<double> empty;
    assert(empty.inverse().rows() == 0 && empty.inverse().cols() == 0);

    Matrix<double> m1({{4.0}});
    Matrix<double> inv1 = m1.inverse();
    assert(approx_eq(inv1[0][0], 0.25));

    Matrix<double> m2({{4.0, 7.0}, {2.0, 6.0}});
    Matrix<double> inv2 = m2.inverse();
    Matrix<double> prod2 = m2.mul_mat(inv2);
    assert(approx_eq(prod2[0][0], 1.0) && approx_eq(prod2[0][1], 0.0));
    assert(approx_eq(prod2[1][0], 0.0) && approx_eq(prod2[1][1], 1.0));

    Matrix<double> m3({{3.0, 0.0, 2.0}, {2.0, 0.0, -2.0}, {0.0, 1.0, 1.0}});
    Matrix<double> inv3 = m3.inverse();
    Matrix<double> prod3 = m3.mul_mat(inv3);
    for (std::size_t r = 0; r < 3; ++r) {
        for (std::size_t c = 0; c < 3; ++c) {
            assert(approx_eq(prod3[r][c], r == c ? 1.0 : 0.0));
        }
    }

    Matrix<double> singular({{1.0, 2.0, 3.0}, {2.0, 4.0, 6.0}, {1.0, 0.0, 1.0}});
    bool threw_singular = false;
    try {
        (void)singular.inverse();
    } catch (const std::runtime_error &) {
        threw_singular = true;
    }
    assert(threw_singular);

    Matrix<double> non_square(2, 3, 1.0);
    bool threw_dim = false;
    try {
        (void)non_square.inverse();
    } catch (const DimensionMismatchError &) {
        threw_dim = true;
    }
    assert(threw_dim);
}
