#ifndef MATRIX_HPP
#define MATRIX_HPP

#include "Exceptions.hpp"
#include "Vector.hpp"
#include <cstddef>
#include <stdexcept>
#include <vector>

template <typename K> class Matrix {
  private:
    std::size_t rows_;
    std::size_t cols_;
    std::vector<std::vector<K>> data_;

    void check_bounds(std::size_t r, std::size_t c) const {
        if (r >= rows_ || c >= cols_) {
            throw std::out_of_range("Matrix: index out of range");
        }
    }

  public:
    Matrix() : rows_(0), cols_(0), data_() {}

    Matrix(std::size_t rows, std::size_t cols, const K &val = K())
        : rows_(rows), cols_(cols), data_(rows, std::vector<K>(cols, val)) {}

    explicit Matrix(const std::vector<std::vector<K>> &rows_data)
        : rows_(rows_data.size()), cols_(rows_data.empty() ? 0 : rows_data[0].size()),
          data_(rows_data) {
        for (std::size_t i = 1; i < rows_; ++i) {
            if (rows_data[i].size() != cols_) {
                throw DimensionMismatchError("Matrix: inconsistent row widths");
            }
        }
    }

    std::vector<K> &operator[](std::size_t r) {
        if (r >= rows_) {
            throw std::out_of_range("Matrix::operator[]: row index out of range");
        }
        return data_[r];
    }

    const std::vector<K> &operator[](std::size_t r) const {
        if (r >= rows_) {
            throw std::out_of_range("Matrix::operator[]: row index out of range");
        }
        return data_[r];
    }

    std::size_t rows() const noexcept { return rows_; }
    std::size_t cols() const noexcept { return cols_; }

    Vector<K> mul_vec(const Vector<K> &vec) const {
        if (cols_ != vec.size()) {
            throw DimensionMismatchError("Matrix::mul_vec: column count must match vector size");
        }

        std::vector<K> out(rows_, K());
        for (std::size_t r = 0; r < rows_; ++r) {
            K sum = K();
            for (std::size_t c = 0; c < cols_; ++c) {
                sum += data_[r][c] * vec[c];
            }
            out[r] = sum;
        }
        Vector<K> result(out);
        return result;
    }

    Matrix<K> mul_mat(const Matrix<K> &mat) const {
        if (cols_ != mat.rows_) {
            throw DimensionMismatchError(
                "Matrix::mul_mat: left column count must match right row count");
        }

        Matrix<K> result(rows_, mat.cols_, K());
        for (std::size_t r = 0; r < rows_; ++r) {
            for (std::size_t k = 0; k < cols_; ++k) {
                const K a_rk = data_[r][k];
                for (std::size_t c = 0; c < mat.cols_; ++c) {
                    result.data_[r][c] += a_rk * mat.data_[k][c];
                }
            }
        }
        return result;
    }

    K trace() const {
        if (rows_ != cols_) {
            throw DimensionMismatchError("Matrix::trace: matrix must be square");
        }

        K result = K();
        for (std::size_t i = 0; i < rows_; ++i) {
            result += data_[i][i];
        }
        return result;
    }

    Matrix<K> transpose() const {
        Matrix<K> result(cols_, rows_, K());
        for (std::size_t r = 0; r < rows_; ++r) {
            for (std::size_t c = 0; c < cols_; ++c) {
                result[c][r] = data_[r][c];
            }
        }
        return result;
    }

    Matrix<K> row_echelon() const {
        Matrix<K> result(*this);
        std::size_t pivot_row = 0;

        for (std::size_t c = 0; c < result.cols_ && pivot_row < result.rows_; ++c) {
            std::size_t nonzero_row = result.rows_;
            for (std::size_t r = pivot_row; r < result.rows_; ++r) {
                if (result[r][c] != K()) {
                    nonzero_row = r;
                    break;
                }
            }
            if (nonzero_row == result.rows_) {
                continue;
            }
            if (nonzero_row != pivot_row) {
                std::swap(result[pivot_row], result[nonzero_row]);
            }

            const K pivot_val = result[pivot_row][c];
            for (std::size_t k = c; k < result.cols_; ++k) {
                result[pivot_row][k] /= pivot_val;
            }

            for (std::size_t r = pivot_row + 1; r < result.rows_; ++r) {
                const K factor = result[r][c];
                if (factor == K()) {
                    continue;
                }
                for (std::size_t k = c; k < result.cols_; ++k) {
                    result[r][k] -= factor * result[pivot_row][k];
                }
            }
            ++pivot_row;
        }
        return result;
    }

    K determinant() const {
        if (rows_ != cols_) {
            throw DimensionMismatchError("Matrix::determinant: matrix must be square");
        }
        if (rows_ == 0) {
            return static_cast<K>(1);
        }

        Matrix<K> work(*this);
        K det = static_cast<K>(1);
        bool negate = false;

        for (std::size_t col = 0; col < rows_; ++col) {
            std::size_t pivot_row = rows_;
            for (std::size_t r = col; r < rows_; ++r) {
                if (work[r][col] != K()) {
                    pivot_row = r;
                    break;
                }
            }

            if (pivot_row == rows_) {
                return K();
            }

            if (pivot_row != col) {
                std::swap(work[col], work[pivot_row]);
                negate = !negate;
            }

            const K pivot = work[col][col];
            det *= pivot;

            for (std::size_t r = col + 1; r < rows_; ++r) {
                const K factor = work[r][col] / pivot;
                if (factor == K()) {
                    continue;
                }
                for (std::size_t c = col; c < cols_; ++c) {
                    work[r][c] -= factor * work[col][c];
                }
            }
        }

        return negate ? -det : det;
    }

    Matrix<K> inverse() const {
        if (rows_ != cols_) {
            throw DimensionMismatchError("Matrix::inverse: matrix must be square");
        }

        const std::size_t n = rows_;
        Matrix<K> aug(n, n * 2, K());
        for (std::size_t r = 0; r < n; ++r) {
            for (std::size_t c = 0; c < n; ++c) {
                aug[r][c] = data_[r][c];
            }
            aug[r][n + r] = static_cast<K>(1);
        }

        for (std::size_t col = 0; col < n; ++col) {
            std::size_t pivot_row = n;
            for (std::size_t r = col; r < n; ++r) {
                if (aug[r][col] != K()) {
                    pivot_row = r;
                    break;
                }
            }
            if (pivot_row == n) {
                throw std::runtime_error("Matrix::inverse: matrix is singular");
            }
            if (pivot_row != col) {
                std::swap(aug[col], aug[pivot_row]);
            }

            const K pivot = aug[col][col];
            for (std::size_t c = col; c < n * 2; ++c) {
                aug[col][c] /= pivot;
            }

            for (std::size_t r = 0; r < n; ++r) {
                if (r == col) {
                    continue;
                }
                const K factor = aug[r][col];
                if (factor == K()) {
                    continue;
                }
                for (std::size_t c = col; c < n * 2; ++c) {
                    aug[r][c] -= factor * aug[col][c];
                }
            }
        }

        Matrix<K> inv(n, n, K());
        for (std::size_t r = 0; r < n; ++r) {
            for (std::size_t c = 0; c < n; ++c) {
                inv[r][c] = aug[r][n + c];
            }
        }
        return inv;
    }

    std::size_t rank(double eps = 1e-9) const {
        if (rows_ == 0 || cols_ == 0) {
            return 0;
        }

        Matrix<K> work(*this);
        std::size_t rank_count = 0;

        for (std::size_t col = 0; col < cols_ && rank_count < rows_; ++col) {
            std::size_t pivot_row = rows_;
            for (std::size_t r = rank_count; r < rows_; ++r) {
                if (std::abs(work[r][col]) > static_cast<K>(eps)) {
                    pivot_row = r;
                    break;
                }
            }

            if (pivot_row == rows_) {
                continue;
            }

            if (pivot_row != rank_count) {
                std::swap(work[rank_count], work[pivot_row]);
            }

            const K pivot = work[rank_count][col];
            for (std::size_t c = col; c < cols_; ++c) {
                work[rank_count][c] /= pivot;
            }

            for (std::size_t r = rank_count + 1; r < rows_; ++r) {
                const K factor = work[r][col];
                if (std::abs(factor) <= static_cast<K>(eps)) {
                    continue;
                }
                for (std::size_t c = col; c < cols_; ++c) {
                    work[r][c] -= factor * work[rank_count][c];
                }
            }

            ++rank_count;
        }

        return rank_count;
    }
};

template <typename K> void print_matrix(const Matrix<K> &mat, std::ostream &os = std::cout) {
    if (mat.rows() == 0 || mat.cols() == 0) {
        os << "[empty " << mat.rows() << "x" << mat.cols() << "]\n";
        return;
    }

    for (std::size_t r = 0; r < mat.rows(); ++r) {
        os << "[";
        for (std::size_t c = 0; c < mat.cols(); ++c) {
            os << mat[r][c];
            if (c + 1 < mat.cols()) {
                os << ", ";
            }
        }
        os << "]\n";
    }
}

#endif