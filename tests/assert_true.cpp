#include "tests.hpp"

void assert_true(bool cond, const char *msg) {
    if (!cond) {
        throw std::runtime_error(msg);
    }
}