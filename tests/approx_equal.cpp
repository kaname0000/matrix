#include "tests.hpp"

bool approx_equal(double a, double b, double eps) { return std::fabs(a - b) <= eps; }