#ifndef EXCEPTIONS_HPP
#define EXCEPTIONS_HPP

#include <cstddef>
#include <stdexcept>
#include <string>
#include <string_view>

class DimensionMismatchError : public std::invalid_argument {
  public:
    explicit DimensionMismatchError(const std::string &message) : std::invalid_argument(message) {}

    static constexpr bool isMismatch(std::size_t lhs, std::size_t rhs) noexcept {
        return lhs != rhs;
    }

    static DimensionMismatchError vectorSize(std::string_view op, std::size_t lhs,
                                             std::size_t rhs) {
        return DimensionMismatchError(std::string(op) + ": vector size mismatch (" +
                                      std::to_string(lhs) + " vs " + std::to_string(rhs) + ")");
    }

    static DimensionMismatchError matrixShape(std::string_view op, std::size_t r1, std::size_t c1,
                                              std::size_t r2, std::size_t c2) {
        return DimensionMismatchError(std::string(op) + ": matrix shape mismatch (" +
                                      std::to_string(r1) + "x" + std::to_string(c1) + " vs " +
                                      std::to_string(r2) + "x" + std::to_string(c2) + ")");
    }

    static void checkVectorSize(std::string_view op, std::size_t lhs, std::size_t rhs) {
        if (isMismatch(lhs, rhs)) {
            throw vectorSize(op, lhs, rhs);
        }
    }

    static void checkMatrixShape(std::string_view op, std::size_t r1, std::size_t c1,
                                 std::size_t r2, std::size_t c2) {
        if (isMismatch(r1, r2) || isMismatch(c1, c2)) {
            throw matrixShape(op, r1, c1, r2, c2);
        }
    }

    static void checkMatMul(std::string_view op, std::size_t lhs_cols, std::size_t rhs_rows) {
        if (isMismatch(lhs_cols, rhs_rows)) {
            throw DimensionMismatchError(
                std::string(op) + ": matrix multiplication dimension mismatch (" +
                std::to_string(lhs_cols) + " cols vs " + std::to_string(rhs_rows) + " rows)");
        }
    }
};

#endif