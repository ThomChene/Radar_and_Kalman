#ifndef INVERSE_CPP
#define INVERSE_CPP
#include "fonctions_matrix.h"

/* Code from rosettacode.org */

void swap_rows(Matrix& A, unsigned i, unsigned j) {
    unsigned columns = A.get_cols();
    for (unsigned column = 0; column < columns; ++column)
        std::swap(A(i, column), A(j, column));
}

/* With Gauss-Jordan we need to reduce row echelon the matrix */

void reduced_row_echelon(Matrix& A) {
    unsigned rows = A.get_rows();
    unsigned columns = A.get_cols();
    for (unsigned row = 0, lead = 0; row < rows && lead < columns; ++row, ++lead) {
        unsigned i = row;
        while (A(i, lead) == 0) {
            if (++i == rows) {
                i = row;
                if (++lead == columns)
                    return;
            }
        }
        swap_rows(A, i, row);
        if (A(row, lead) != 0) {
            double f = A(row, lead);
            for (unsigned column = 0; column < columns; ++column)
                A(row, column) /= f;
        }
        for (unsigned j = 0; j < rows; ++j) {
            if (j == row)
                continue;
            double f = A(j, lead);
            for (unsigned column = 0; column < columns; ++column)
                A(j, column) -= f * A(row, column);
        }
    }
}

Matrix inv(Matrix A)
{
    unsigned cols = A.get_cols();
    assert(cols == A.get_rows());
    Matrix B(cols,2*cols);
    A = A + 0.1*Matrix(A.get_rows(),cols,'i');
    for (unsigned row = 0; row < cols; ++row) {
        for (unsigned column = 0; column < cols; ++column)
            B(row, column) = A(row, column);
        B(row, row + cols) = 1;
    }
    reduced_row_echelon(B);
    Matrix inv(cols, cols);
    for (unsigned row = 0; row < cols; ++row) {
        for (unsigned column = 0; column < cols; ++column)
            inv(row, column) = B(row, column + cols);
    }
    return inv;
}

#endif