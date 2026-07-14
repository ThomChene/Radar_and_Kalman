#include <stdio.h>
#include <vector>
#include <cmath>
#include <iostream>
#include <fstream>
#include <random>

#include "./Matrix/fonctions_matrix.h"
#include "./Matrix/matrix_types.cpp"
#include "./Matrix/matrix_operators.cpp"

#include "./System_model/fonctions_system.h"
#include "./System_model/Evolution_system/system_initial.cpp"

#include "./Algorithms/Kalman/filter.h"
#include "./Algorithms/Kalman/kalman.cpp"

int main()
{
    unsigned size_state(2);
    Matrix initial_state(size_state,1);
    unsigned size_measured(4);
    /* Noise */
    char type_noise('g');
    unsigned size_noise(size_measured);
    Matrix sigma_noise(size_noise,size_noise,'i');
    Matrix mean_noise(size_noise,1,'o');
    /* Evolution State */
    char type_evolution('g');
    char type_initial_state('o');
    Matrix sigma_evol(size_state,size_state,'i');
    Matrix mean_evol(size_state,1,'o');
    /* Evolution System */
    char type_system('g');
    /* Measurement */

    /* Loop */
    unsigned t_max = 10;
    /**********************/
    /*** Initial System ***/
    /**********************/
    System system(size_measured, type_noise, sigma_noise, mean_noise, initial_state, type_evolution, sigma_evol, mean_evol);
    Filter filter(system);

    /******************/
    /*** Start loop ***/
    /******************/

    std::ofstream outf;
    outf.open("./Images/Kalman/plot.dat");
    for (unsigned d=0;d<size_state;d++)
        {
            outf << "S_axis" << d << ' ';
        }
        for (unsigned d=0;d<size_state;d++)
        {
            outf << "S_hat_axis"<< d << ' ';
        }
    outf << '\n';

    Matrix s = system.getstate();
    Matrix s_hat = filter.getmS_hat();
    for (unsigned d=0;d<size_state;d++)
        {
            outf << s(d,0)<< ' ';
        }
        for (unsigned d=0;d<size_state;d++)
        {
            outf << s_hat(d,0)<< ' ';
        }
        outf << '\n';

    std::ofstream outf2;
    outf2.open("./Images/Kalman/ellipsoid.dat");
    outf2 << "l1 " << "l2 " << "theta";
    outf2 << '\n';

    for (unsigned t=0;t<t_max;t++)
    {
        /** State evolves **/
        system.update_state();
        /** Receive observation **/
        Matrix y = system.measurement();
        //std::cout << "y=" << '\n';
        //y.print();
        Matrix s = system.getstate();
        //std::cout << "s=" << '\n';
        //s.print();
        /** Updates Knowledge **/
        Matrix H = system.getH();
        Matrix M = system.getM();
        filter.kalman_update(y,H,M);
        Matrix s_hat = filter.getmS_hat();
        //Matrix diff = s-s_hat;
        //std::cout << "s-s_hat=" << '\n';
        //diff.print();
        for (unsigned d=0;d<size_state;d++)
        {
            outf << s(d,0)<< ' ';
        }
        for (unsigned d=0;d<size_state;d++)
        {
            outf << s_hat(d,0)<< ' ';
        }
        outf << '\n';

        if(size_state == 2)
        {
            Matrix C = filter.getC();
            /* Determinant of C-x*Identity matrix has two roots */
            float Delta = pow(C(0,0)+C(1,1),2) - 4*(C(0,0)*C(1,1)-C(0,1)*C(1,0));
            float lambda1 = (C(0,0)+C(1,1)+sqrt(Delta))/2;
            float lambda2 = (C(0,0)+C(1,1)-sqrt(Delta))/2;
            /* For the eigenvectors we solve the system (C-x*Identity)*y = 0 */
            float y2 = C(0,0)-lambda1;
            float y1 = -C(0,1);
            /* 0.95 quantile chi2 law with 2 degree of freedom => chi2(0.05) = 6 */
            outf2 << sqrt(lambda1*6) << " ";
            outf2 << sqrt(lambda2*6) << " ";
            if(y2==0)
            {
                outf2 << 0;
            }
            else
            {
                outf2 << std::asin(y2/sqrt(pow(y1,2) + pow(y2,2)))*360/2/3.14;
            }
            outf2 << '\n';
        }
        /** System evolves **/
        //system.update_system();
    }
    outf.close();
    outf2.close();

    return 0;

}
