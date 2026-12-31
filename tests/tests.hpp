#ifndef TESTS_HPP
#define TESTS_HPP

#include "../Matrix.hpp"
#include "../Vector.hpp"
#include "../VectorOps.hpp"
#include <cassert>
#include <cmath>
#include <exception>
#include <iostream>
#include <stdexcept>
#include <vector>

void assert_true(bool cond, const char *msg);
bool approx_equal(double a, double b, double eps = 1e-9);

void test_add_sub_scl();
void test_linear_combination();
void test_lerp();
void test_dot();
void test_norms();
void test_angle_cos();
void test_cross_product();

void test_matrix_mul();
void test_matrix_trace();
void test_matrix_transpose();
void test_matrix_row_echelon();
void test_determinant();
void test_inverse();
void test_rank();

#endif