#ifndef EXCEPTIONS_HPP
#define EXCEPTIONS_HPP

#include <cstddef>
#include <stdexcept>
#include <string>

class DimensionMismatchError : public std::invalid_argument
{
public:
    explicit DimensionMismatchError(const std::string& message)
        : std::invalid_argument(message) {}

    static DimensionMismatchError vectorSize(const char* op, std::size_t lhs, std::size_t rhs)
    {
        return DimensionMismatchError(
            std::string(op) + ": vector size mismatch (" +
            std::to_string(lhs) + " vs " + std::to_string(rhs) + ")"
        );
    }

    static DimensionMismatchError matrixShape(
        const char* op,
        std::size_t r1, std::size_t c1,
        std::size_t r2, std::size_t c2
    )
    {
        return DimensionMismatchError(
            std::string(op) + ": matrix shape mismatch (" +
            std::to_string(r1) + "x" + std::to_string(c1) + " vs " +
            std::to_string(r2) + "x" + std::to_string(c2) + ")"
        );
    }
};

#endif