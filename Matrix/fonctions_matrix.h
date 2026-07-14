#ifndef FONCTIONS_MATRIX_H
#define FONCTIONS_MATRIX_H
#include <vector>
#include <iostream>
#include <cassert>
#include <cmath>

class Matrix
{
private:
    unsigned mRows;
    unsigned mCols;
    std::vector<double> mData;
public:
    Matrix(unsigned rows=0, unsigned cols=0):mRows(rows),mCols(cols),mData(rows * cols){};
    Matrix(unsigned rows, unsigned cols, char type_matrix);
    Matrix(unsigned rows, unsigned cols, std::vector<double> data):mRows(rows),mCols(cols),mData(data){};
    double operator()(unsigned i, unsigned j) const {return mData[i * mCols + j];};
    double& operator()(unsigned i, unsigned j) {return mData[i * mCols + j];};
    unsigned get_rows() const{return mRows;};
    unsigned get_cols() const{return mCols;};
    void const print();
    void change_row(int row, Matrix new_row);
    void change_column(int column, Matrix new_column);
    void const save_matrix(const char * name_file);
    Matrix T();
};

/***********************************/
/********* Print Matrices **********/
/***********************************/
void const Matrix::print()
{
    for (unsigned i=0; i<mRows; i++){
        for(unsigned j=0; j<mCols; j++){
            std::cout << mData[i * mCols + j] << ' ';
        }
        std::cout << '\n';
    }
    std::cout << '\n';
};

void const Matrix::save_matrix(const char * name_file){
    std::ofstream outf;
    outf.open(name_file);
    for(int i = 0;i<mRows;i++){
        for(int j = 0;j<mCols-1;j++){
            outf << mData[i * mCols + j] << ' ';
        }
        outf<< mData[i * mCols + mCols-1]<<'\n';
    }
    outf.close();
};

Matrix read_matrix(const char * name_file,int rows,int cols){ 
    std::ifstream file(name_file);
    std::vector<double> arr;
    double var;
    while(!file.eof())
    {
        file >> var;
        arr.push_back(var);
    }
    Matrix mat = Matrix(rows,cols,arr);
    file.close();
    return mat;
};

/***********************************/
/******** Matrix Transpose *********/
/***********************************/
Matrix Matrix::T()
{
    Matrix Transpose = Matrix(mCols,mRows);
    for (unsigned i=0;i<mRows;i++)
    {
        for (unsigned j=0;j<mCols;j++)
        {
            Transpose(j,i) = mData[i * mCols + j];
        }
    }
    return Transpose;
};

/***********************************/
/******** Matrix Operators *********/
/***********************************/
Matrix operator*(Matrix A, Matrix B);
Matrix operator*(double a, Matrix B);
Matrix operator+(Matrix A, Matrix B);
Matrix operator-(Matrix A, Matrix B);
bool operator!=(Matrix A, Matrix B);

/***********************************/
/******** Matrix Functions *********/
/***********************************/
void Matrix::change_row(int row, Matrix new_row){
    assert(new_row.get_cols()==mCols);
    for (unsigned j=0;j<mCols;j++)
    {
        mData[row * mCols + j] = new_row(0,j);
    }
}

void Matrix::change_column(int column, Matrix new_column){
    assert(new_column.get_rows()==mRows);
    for (unsigned i=0;i<mRows;i++)
    {
        mData[i * mCols + column] = new_column(i,0);
    }
}

void reduced_row_echelon(Matrix& A);
void swap_rows(Matrix& A, unsigned i, unsigned j);
Matrix cholesky(Matrix A);
Matrix inv(Matrix A);

/***********************************/
/********* Scalar Products *********/
/***********************************/

double scalar_prod(Matrix A, Matrix B){
    assert(A.get_rows() == B.get_rows());
    assert(A.get_cols() == 1);
    assert(B.get_cols() == 1);
    return (A.T()*B)(0,0);
}

double norm(Matrix A){
    assert(A.get_cols() == 1);
    return sqrt((A.T()*A)(0,0));
}

double cos(Matrix A, Matrix B){
    assert(A.get_rows() == B.get_rows());
    assert(A.get_cols() == 1);
    assert(B.get_cols() == 1);
    return (A.T()*B)(0,0)/norm(A)/norm(B);
}

#endif