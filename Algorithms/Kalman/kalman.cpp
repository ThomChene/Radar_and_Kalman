#include "./filter.h"
#include "../Matrix/inverse.cpp"
#include "../Matrix/fonctions_matrix.h"
/* Equations:
s(t+1) = M(t)s(t) + w1(t)
y(t) = H(t)s(t) + w2(t)
*/
void Filter::kalman_update(Matrix y, Matrix H, Matrix M)
{
Matrix Sigma = getSigma();
Matrix Sigma2 = getSigma2();
/* Prediction s at time t => s_hat(t)*/
/* Prediction s at time t+1 => s_hat(t+1) = M(t)s_hat(t)*/
mS_hat = M*mS_hat;
/* Covariance s at time t => C(t)*/
/* Covariance s at time t+1 => C(t+1) = M(t)C(t)MT(t) + Sigma*/
mC = M*mC*M.T() + Sigma;
/* Prediction y at time t => y_hat(t) = H(t)s_hat(t)*/
/* Prediction y at time t+1 => y_hat(t+1) = H(t+1)M(t)s_hat(t)*/
Matrix y_hat = H*M*mS_hat;
/* Covariance y at time t+1 => C_y(t+1) = H(t+1)C(t+1)HT(t+1) + Sigma2*/
Matrix C_y = H*mC*H.T() + Sigma2;
//Matrix C_y = H*mC*H.T();
/* Kalman gain at time t+1 => K(t+1) = C(t+1)HT(t+1)(C_y(t+1))^(-1)*/
Matrix K = mC*H.T()*inv(C_y);
/* Updates covariance s */
mC = mC - mC*H.T()*inv(C_y)*H*mC;
/* Filtering s at time t+1 => s_filter(t+1) = s_hat(t+1) + K(t+1)(y(t+1)-y_hat(t+1))*/
mS_hat = mS_hat + K*(y-y_hat);

}
