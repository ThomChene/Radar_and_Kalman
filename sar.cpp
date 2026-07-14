#include <stdio.h>
#include <vector>
#include <list>
#include <cmath>
#include <iostream>
#include <fstream>
#include <random>

#include "./Matrix/fonctions_matrix.h"
#include "./Matrix/matrix_types.cpp"
#include "./Matrix/matrix_operators.cpp"

#include "./Maps/random_city.cpp"

#include "./Algorithms/Signal/Signal.h"
#include "./Algorithms/Signal/Signal.cpp"

#include "./Algorithms/Beamforming/beamforming.cpp"

#include "./Algorithms/SAR/SAR.cpp"

#include "parameters.h"

#include "./System_model/3D_Environment/Env_3D.h"
#include "./System_model/3D_Environment/Face_2D.h"
#include "./System_model/3D_Environment/Object.h"
#include "./System_model/3D_Environment/Ray.h"

#include "./System_model/3D_Environment/Env_3D.cpp"
#include "./System_model/3D_Environment/Face_2D.cpp"
#include "./System_model/3D_Environment/Object.cpp"
#include "./System_model/3D_Environment/Ray.cpp"

/* Different time instant */
int main() 
{
    bool test_1 = true;
    bool test_2 = true;

    int max_time = 100;
    float step_movement = 3;
    float length_synthetic = 100;

    Matrix image_raw_matched_filter = read_matrix("./Images/Raytracing/image_raw_matched_filter.txt",max_time,global_samples_chirp + global_samples_measured - 1);

    if (test_1){
        std::vector<int> number_points_per_dimension = {100,100,10};
        Matrix positions_receiver = Matrix(image_raw_matched_filter.get_rows(),3);

        float x = 1000-global_height_satellite*tan(global_angle_theta);

        for (int row = 0;row<image_raw_matched_filter.get_rows();row++){
            positions_receiver(row,0) = x;
            positions_receiver(row,1) = row*step_movement;
            positions_receiver(row,2) = global_height_satellite;
        }
        std::vector<float> min_and_max = {0,2000,0,300,0,300};

        std::vector<Matrix*> Images = improved_synthesis(image_raw_matched_filter, global_begin_measurement, global_end_measurement-global_begin_measurement, positions_receiver, number_points_per_dimension, min_and_max);
            
        (Images[0])->save_matrix("./Images/Raytracing/image_synthesis0.txt");
        (Images[1])->save_matrix("./Images/Raytracing/image_synthesis1.txt");
        (Images[2])->save_matrix("./Images/Raytracing/image_synthesis2.txt");
    }
    if(test_2){
        Matrix image = synthesis(image_raw_matched_filter,step_movement,length_synthetic, global_height_satellite);
        image.save_matrix("./Images/Raytracing/image_synthesis.txt");
    }
    return 0;
}