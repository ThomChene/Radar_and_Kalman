#ifndef BEAMFORMING_CPP
#define BEAMFORMING_CPP

#include "../../Matrix/fonctions_matrix.h"
#include <fstream>
#include <iostream>

float sinc(float x){
    if (x==0){
        return 1;
    }
    else{
        return sin(M_PI*x)/(M_PI*x);
    }
}

class Beamforming
{
private:
    Matrix mDiagramBeam;
    float mMin_theta;
    float mMax_theta;
    float mMin_phi;
    float mMax_phi;
    Matrix mDirection;
public:
    Beamforming() = default;
    Beamforming(const std::string& type, float L, float l, int precision, float wavelength, Matrix direction_beam);
    Matrix get_beamforming(){return mDiagramBeam;};
    float get_min_theta(){return mMin_theta;};
    float get_max_theta(){return mMax_theta;};
    float get_min_phi(){return mMin_phi;};
    float get_max_phi(){return mMax_phi;};
    Matrix get_direction(){return mDirection;};
};

Beamforming::Beamforming(const std::string& type, float L, float l, int precision, float wavelength, Matrix direction_beam)
:mDiagramBeam(Matrix(precision,precision,'o')), 
mMin_theta(0),
mMax_theta(0), 
mMin_phi(0), 
mMax_phi(0),
mDirection(direction_beam)
{
    /* creates a matrix with the intensity of the beam in a specific direction (direction_beam). It is in spheric coordinates(radians) */
    std::ofstream outf("./Images/Raytracing/beam_pattern_theory.txt");
    /* For a rectangular antenna with dimensions L and l the beam shape in the direction normal to the antenna is in sinc */
    /* We only look at the region around the main lobe */
    mMin_phi = std::max(-M_PI,-3.0*wavelength/L);
    mMax_phi = std::min(M_PI,3.0*wavelength/L);
    /* We aim at around the direction (1,0,0) */
    mMin_theta = std::max(0.0,M_PI/2-3.0*wavelength/l);
    mMax_theta = std::min(M_PI,M_PI/2+3.0*wavelength/l);

    for(int theta=0;theta<mDiagramBeam.get_rows();theta++){
        for(int phi=0;phi<mDiagramBeam.get_cols();phi++){
            if (type=="sinc"){
                /* Uniform distribution on a sphere */
                float phi_radian = (mMax_phi-mMin_phi)*phi/mDiagramBeam.get_cols()+ mMin_phi;
                float theta_radian = (mMax_theta-mMin_theta)*acos(2.0*theta/mDiagramBeam.get_rows()-1)/M_PI+ mMin_theta;
                float x = sin(theta_radian)*cos(phi_radian);
                float y = sin(theta_radian)*sin(phi_radian);
                float z = cos(theta_radian);

                float sinc_y = sinc(L*y/wavelength);
                float sinc_z = sinc(l*z/wavelength);

                mDiagramBeam(theta,phi) = sinc_y*sinc_z;
                outf << abs(mDiagramBeam(theta,phi)) << ' ' << phi_radian+direction_beam(0,0) << ' ' << theta_radian+direction_beam(1,0) << '\n';
            }
        }
    }
    outf.close();
};
#endif
