#include "tests.hpp"

void test_determinant() {
    Matrix<double> empty;
    assert_true(approx_equal(empty.determinant(), 1.0), "empty matrix determinant");

    Matrix<double> m1({{5.0}});
    assert_true(approx_equal(m1.determinant(), 5.0), "1x1 matrix determinant");

    Matrix<double> m2({{3.0, 8.0}, {4.0, 6.0}});
    assert_true(approx_equal(m2.determinant(), -14.0), "2x2 matrix determinant");

    Matrix<double> m3({{6.0, 1.0, 1.0}, {4.0, -2.0, 5.0}, {2.0, 8.0, 7.0}});
    assert_true(approx_equal(m3.determinant(), -306.0), "3x3 matrix determinant");

    Matrix<double> swap({{0.0, 2.0, 3.0}, {1.0, 5.0, 7.0}, {4.0, 1.0, 2.0}});
    assert_true(approx_equal(swap.determinant(), -5.0), "row swap matrix determinant");

    Matrix<double> singular({{1.0, 2.0, 3.0}, {2.0, 4.0, 6.0}, {1.0, 0.0, 1.0}});
    assert_true(approx_equal(singular.determinant(), 0.0), "singular matrix determinant");

    Matrix<double> non_square(2, 3, 1.0);
    bool threw = false;
    try {
        (void)non_square.determinant();
    } catch (const DimensionMismatchError &) {
        threw = true;
    }
    assert_true(threw, "non-square matrix throws DimensionMismatchError");
}