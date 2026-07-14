#include "fonctions_matrix.h"
#include <random>

/* Initializes a Matrix */
Matrix::Matrix(unsigned rows, unsigned cols, char type_matrix):
    mRows(rows),
    mCols(cols),
    mData(rows * cols)
{
    /* Zero Matrix */
    if(type_matrix == 'o')
    {
    }

    /* Identity Matrix */
    if(type_matrix == 'i')
    {
        assert(mRows == mCols);
        for(int i=0; i<mRows; i++)
            mData[i*mCols + i] = 1;
    }
    /* Gaussian Matrix with zero mean and identity covariance*/
    if(type_matrix == 'g')
    {
        std::random_device rd;
        std::mt19937 gen(rd());
        for(int i=0; i<mRows; i++){
            for(int j=0; j<mCols; j++){
                std::normal_distribution<> d(0, 1);
                mData[i*mCols + j] = d(gen);
            }
        }
    }  
    /* Only ones */
    if(type_matrix == '1')
    {
        for(int i=0; i<mRows; i++){
            for(int j=0; j<mCols; j++){
                mData[i*mCols + j] = 1;
            }
        }
    }  
}
