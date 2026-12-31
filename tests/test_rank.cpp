#include "tests.hpp"

void test_rank() {
    Matrix<double> empty;
    assert_true(empty.rank() == 0, "empty matrix rank");

    Matrix<double> zero_mat(3, 4, 0.0);
    assert_true(zero_mat.rank() == 0, "zero matrix rank");

    Matrix<double> identity({
        {1.0, 0.0, 0.0},
        {0.0, 1.0, 0.0},
        {0.0, 0.0, 1.0},
    });
    assert_true(identity.rank() == 3, "identity matrix rank");

    Matrix<double> dependent_rows({
        {1.0, 2.0, 3.0},
        {2.0, 4.0, 6.0},
        {3.0, 6.0, 9.0},
    });
    assert_true(dependent_rows.rank() == 1, "linearly dependent rows rank");

    Matrix<double> rect_tall({
        {1.0, 2.0},
        {2.0, 4.0},
        {0.0, 1.0},
    });
    assert_true(rect_tall.rank() == 2, "tall matrix rank");

    Matrix<double> rect_wide({
        {1.0, 0.0, 2.0, 1.0},
        {0.0, 1.0, 3.0, 4.0},
    });
    assert_true(rect_wide.rank() == 2, "wide matrix rank");

    Matrix<double> swap_pivot({
        {0.0, 0.0, 5.0},
        {0.0, 2.0, 1.0},
        {3.0, 4.0, 6.0},
    });
    assert_true(swap_pivot.rank() == 3, "pivot swap matrix rank");

    Matrix<double> near_zero({
        {1.0, 1.0},
        {1.0, 1.0 + 1e-12},
    });
    assert_true(near_zero.rank() == 1, "near-zero eps threshold rank");
}
