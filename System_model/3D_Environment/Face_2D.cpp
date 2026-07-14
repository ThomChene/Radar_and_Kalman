#ifndef FACE_2D_CPP
#define FACE_2D_CPP
#include "Face_2D.h"

void Face_2D::compute_face_from_vertices(){
    /* Check points are not the same */
    Matrix Vector1 = *mP2-*mP1;
    Matrix Vector2 = *mP3-*mP1;
    assert(Vector1!=Vector2);
    /* Cross Product to compute the normal */
    mEquation_normal_plane(0,0) = Vector1(1,0)*Vector2(2,0)-Vector1(2,0)*Vector2(1,0);
    mEquation_normal_plane(1,0) = Vector1(2,0)*Vector2(0,0)-Vector1(0,0)*Vector2(2,0);
    mEquation_normal_plane(2,0) = Vector1(0,0)*Vector2(1,0)-Vector1(1,0)*Vector2(0,0);
    mOffset = -scalar_prod(mEquation_normal_plane,*mP1);

    mSquaredNormFirstVector = pow(norm(Vector1),2);
    mSquaredNormSecondVector = pow(norm(Vector2),2);
    mScalarProductVectors = scalar_prod(Vector1,Vector2);
};

Face_2D::Face_2D(Matrix *const P1, Matrix *const P2, Matrix *const P3):
    mP1(P1),
    mP2(P2),
    mP3(P3),
    mEquation_normal_plane(3,1),
    mOffset{0},
    mSquaredNormFirstVector{0},
    mSquaredNormSecondVector{0},
    mScalarProductVectors{0}
{
    compute_face_from_vertices();
};

#endif