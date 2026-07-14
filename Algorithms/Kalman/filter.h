#ifndef FILTER_H
#define FILTER_H
#include "../Matrix/fonctions_matrix.h"
#include "../System_model/fonctions_system.h"

/* Equations:
s(t+1) = M(t)s(t) + w1(t)
y(t) = H(t)s(t) + w2(t)
*/
class Filter
{
private:
    System mSystem;
    Matrix mS_hat;
    Matrix mC;
public:
    /*Filter(Matrix M,Matrix H,Matrix Sigma,Matrix Sigma2,Matrix s_hat):mM(M),mH(H),mSigma(Sigma),mSigma2(Sigma2),ms_hat(s_hat){};*/
    Filter(System system):mSystem(system),mS_hat(system.getInitial_state()),mC(Matrix(system.getSize_state(),system.getSize_state(),'o')){};
    void kalman_update(Matrix y, Matrix H, Matrix M);
    //Matrix getM(){return mSystem.getM();};
    //Matrix getH(){return mSystem.getH();};
    //Matrix getH(){return *mSystem.get_pointerH();};
    Matrix getSigma(){return mSystem.getSigma_evol();};
    Matrix getSigma2(){return mSystem.getSigma_noise();};
    Matrix getC(){return mC;};
    Matrix getmS_hat(){return mS_hat;};
};

#endif