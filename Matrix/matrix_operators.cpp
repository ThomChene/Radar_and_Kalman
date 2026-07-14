#include "fonctions_matrix.h"
#include <iostream>
Matrix operator*(Matrix A, Matrix B)
{
    assert(A.get_cols() == B.get_rows());
    unsigned output_rows = A.get_rows();
    unsigned output_cols = B.get_cols();
    unsigned L = A.get_cols();
    Matrix C(output_rows,output_cols);
    for (unsigned rows=0;rows<output_rows;rows++){
        for (unsigned cols=0;cols<output_cols;cols++){
            C(rows,cols) = 0;
            for (unsigned l=0;l<L;l++){
                C(rows,cols) = C(rows,cols) + A(rows,l)*B(l,cols);
            }
        }
    }
    return C;
}

Matrix operator*(double a, Matrix B)
{
    unsigned output_rows = B.get_rows();
    unsigned output_cols = B.get_cols();
    Matrix C(output_rows,output_cols);
    for (unsigned rows=0;rows<output_rows;rows++){
        for (unsigned cols=0;cols<output_cols;cols++){
            C(rows,cols) = a*B(rows,cols);
        }
    }
    return C;
}

Matrix operator+(Matrix A, Matrix B)
{
    unsigned a_rows = A.get_rows();
    unsigned a_cols = A.get_cols();
    unsigned b_rows = B.get_rows();
    unsigned b_cols = B.get_cols();
    assert(a_rows == b_rows);
    assert(a_cols == b_cols);
    Matrix C(a_rows,a_cols);
    for (unsigned rows=0;rows<a_rows;rows++){
        for (unsigned cols=0;cols<a_cols;cols++){
            C(rows,cols) = A(rows,cols)+B(rows,cols);
        }
    }
    return C;
}

Matrix operator-(Matrix A, Matrix B)
{
    return A + (-1)*B;
}


bool operator!=(Matrix A, Matrix B)
{
    unsigned a_rows = A.get_rows();
    unsigned a_cols = A.get_cols();
    unsigned b_rows = B.get_rows();
    unsigned b_cols = B.get_cols();
    if ((a_rows == b_rows) and (a_cols == b_cols)){
        for (unsigned rows=0;rows<a_rows;rows++){
            for (unsigned cols=0;cols<a_cols;cols++){
                if (A(rows,cols)!=B(rows,cols)){
                    return true;
                }
            }
        }
        return false;

    }
    else{
        return true;
    }
}
