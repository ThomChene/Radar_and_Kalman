#ifndef FONCTIONS_SYSTEM_H
#define FONCTIONS_SYSTEM_H
#include "../Matrix/fonctions_matrix.h"
#include "../Matrix/cholesky.cpp"
#include <random>

class System
{
private:
    unsigned mSize_state; /* Size of the vector corresponding to the state */
    Matrix mState;

    /* Measurement */
    unsigned mSize_measured; /* Size of the vector measured at each time */
    Matrix mH; /* Signal measured is mH*mState + noise */
    char mType_noise; /* Type of noise during the measurement */
    /*'g' = gaussian noise additive with Mean and covariance Sigma*/
    Matrix mSigma_noise;
    Matrix mMean_noise;
    Matrix mCholesky_noise; /* Cholesky of the covariance to generate the noise from a white noise */

    /* Evolution State */
    Matrix mInitial_state;
    char mType_evolution; 
    /*'g' = gaussian linear, mState = mM*mState + noise*/
    Matrix mM;
    Matrix mSigma_evol;
    Matrix mMean_evol;
    Matrix mCholesky_evol;

    /* Evolution System */
    char mType_system;
    /*'g' = gaussian, mM = mM + gaussian noise, mH = mH + gaussian noise*/
public:
    /* For gaussian noise*/
    System(unsigned size_measured, char type_noise, Matrix sigma_noise, Matrix mean_noise, Matrix initial_state, char type_evolution, Matrix sigma_evol, Matrix mean_evol);

    Matrix measurement();
    void update_state();
    void update_system();

    void setH(Matrix H){mH = H;};
    void setM(Matrix M){mM = M;};

    Matrix getH(){return mH;};
    Matrix getM(){return mM;};
    Matrix getSigma_noise(){return mSigma_noise;};
    Matrix getSigma_evol(){return mSigma_evol;};
    Matrix getInitial_state(){return mInitial_state;};
    unsigned getSize_state(){return mSize_state;};
    Matrix getstate(){return mState;};
};

/*** Initial system ***/
System::System(unsigned size_measured, char type_noise, Matrix sigma_noise, Matrix mean_noise, Matrix initial_state, char type_evolution, Matrix sigma_evol, Matrix mean_evol):
mSize_state(initial_state.get_rows()), mState(initial_state), mSize_measured(size_measured),mH(Matrix(size_measured,mSize_state,'g')), mType_noise(type_noise), mSigma_noise(sigma_noise), mMean_noise(mean_noise), mCholesky_noise(cholesky(sigma_noise)), mInitial_state(initial_state), mType_evolution(type_evolution), mM(Matrix(mSize_state,mSize_state,'i')), mSigma_evol(sigma_evol), mMean_evol(mean_evol), mCholesky_evol(cholesky(sigma_evol))
{  
};

/*** Measurement ***/
Matrix System::measurement()
{
    Matrix y = Matrix(mSize_measured,1);
    Matrix n(mSize_measured,1,'g');
    Matrix w = mCholesky_noise*n + mMean_noise;
    //if (mType_noise=='g')
    //y = mH*mState + w;
    y = mH*mState + w;
    return y;
};

/*** Update state ***/
void System::update_state()
{
    Matrix n(mSize_state,1,'g');
    Matrix w = mCholesky_evol*n + mMean_evol;
    //if (mType_evolution == 'g')
    mState = mM*mState + w;
};

/*** Update system ***/
void System::update_system()
{
    //if (mType_system == 'g')
    mM = mM + 0.1*Matrix(mSize_state,mSize_state,'g');
    mH = mH + 0.1*Matrix(mSize_measured,mSize_state,'g');
};

#endif
