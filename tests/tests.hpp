#ifndef TESTS_HPP
#define TESTS_HPP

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

template <typename K> void print_vector(const char *label, const Vector<K> &v);

void test_add_sub_scl();
void test_linear_combination();
void test_lerp();
void test_dot();
void test_norms();
void test_angle_cos();
void test_cross_product();

#endif