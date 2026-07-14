#ifndef FACE_2D_H
#define FACE_2D_H
#include "../../Matrix/fonctions_matrix.h"
#include "Env_3D.h"

class Face_2D
{
/* Each face is composed of 3 points P1,P2,P3 (vertices)
We compute the normal of the plane (it will be oriented such that P1,P2,P3 are in anti clockwise order)
The normal and the offset fully determine the plane */
private:
    Matrix *const mP1;
    Matrix *const mP2;
    Matrix *const mP3;
    float mSquaredNormFirstVector;
    float mSquaredNormSecondVector;
    float mScalarProductVectors;
    Matrix mEquation_normal_plane;
    float mOffset;
public:
    Face_2D(Matrix *const P1, Matrix *const P2, Matrix *const P3);
    float offset() const{return mOffset;};
    void compute_face_from_vertices();
    Matrix get_normal() const{return mEquation_normal_plane;};
    Matrix P1() const{return *mP1;};
    Matrix P2() const{return *mP2;};
    Matrix P3() const{return *mP3;};
    float SquaredNormFirstVector() const{return mSquaredNormFirstVector;};
    float SquaredNormSecondVector() const{return mSquaredNormSecondVector;};
    float ScalarProductVectors() const{return mScalarProductVectors;};
};

#endif