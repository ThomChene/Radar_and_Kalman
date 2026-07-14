#include "fonctions_matrix.h"
#include <cmath>

/* Applies cholesky algorithm to a matrix */
Matrix cholesky(Matrix A)
{
    unsigned n = A.get_rows();
    Matrix B = Matrix(n,n,'o');
    for (unsigned i = 0; i < n; ++i) 
    {
        for (unsigned k = 0; k < i; ++k) 
        {
            double value = A(i, k);
            for (size_t j = 0; j < k; ++j)
                value -= B(i, j) * B(k, j);
            B(i, k) = value/B(k, k);
        }
        double value = A(i, i);
        for (size_t j = 0; j < i; ++j)
            value -= B(i, j) * B(i, j);
        B(i, i) = std::sqrt(value);
    }
    return B;
}