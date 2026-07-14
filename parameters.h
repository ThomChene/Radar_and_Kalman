#ifndef PARAMETERS_H
#define PARAMETERS_H
#include <cmath>
#include <fstream>
#include <iostream>

/* Parameters simulation */
const int global_precision_beamforming = 100; /* precision parameter for the size of the matrix corresponding to the beam pattern*/
const float global_min_power_ray = pow(10,-15); /* Minimum power that a ray can reach before being suppressed*/
const int global_n_rays = 100; /* Number of rays */

const float global_L = 5; /* size antenna */
const float global_l = 5; /* size antenna */
const float global_c = 3*pow(10,9);

const float global_height_satellite = 10000;
const float global_angle_theta = M_PI/5;
const float global_angle_phi = 0;

const float global_wavelength = pow(10,-1);
const float global_bandwidth_chirp = 5*pow(10,7);
const float max_time_chirp = pow(10,-6); /* chirp lasts for this much */
const float global_K_chirp = global_bandwidth_chirp/max_time_chirp; /* K*max_time_chirp corresponds to the bandwidth of the chirp*/

const float global_begin_measurement = 2.0*global_height_satellite/global_c;

const float global_end_measurement = max_time_chirp+2.0*global_height_satellite/global_c/std::cos(std::min(global_angle_theta+3.0*global_wavelength/global_l,M_PI/2-0.1))/std::cos(std::min(global_angle_phi+3.0*global_wavelength/global_L,M_PI/2-0.1));

const int global_samples_measured = 300;
const float global_sample_rate = global_samples_measured/(global_end_measurement-global_begin_measurement);
const int global_samples_chirp = int(max_time_chirp*global_sample_rate);

#endif