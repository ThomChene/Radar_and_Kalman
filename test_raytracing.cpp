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
#include "./Maps/stairs.cpp"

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

/*
To do:
- creer tenseurs
- generaliser angle et position initiale satellite et taille beam
- multiplier signal par attenuation ray
- random mountain
- plot map becomes 2D with colors for height
- retro propagation avec attenuation
- doesnt plot when the object has no face
- include only folders
- if object is not movable then vertices and faces are const
*/

int main() 
{
    assert((global_wavelength/2)<std::min(global_L,global_l));
    assert(0<global_angle_theta<M_PI/2);

    const bool visualize = true;
    const char * name = "./Images/Raytracing/city.txt";
    Env_3D env(name);

    env.random_city(visualize);
    //env.stairs(visualize);

    /* Signal to send */
    Signal* impulsion = chirp(global_samples_chirp, global_sample_rate, global_K_chirp, 1);
    impulsion->save_signal("./Images/Raytracing/chirp.txt");

    /* Position receiver and transmitter */
    float x_satellite = 1000-global_height_satellite*tan(global_angle_theta);
    float y_satellite = 0;
    float x_1 = global_height_satellite*tan(std::max(global_angle_theta-3.0*global_wavelength/global_l,0.0))+x_satellite;
    float x_2 = global_height_satellite*tan(std::min(global_angle_theta+3.0*global_wavelength/global_l,M_PI/2))+x_satellite;

    std::cout<<"Region on x axis between "<<x_1<<" and "<<x_2<<" meters" <<'\n';

    Matrix* P_receiver1 = new Matrix(3,1,{x_satellite,y_satellite,global_height_satellite});
    Matrix* P_receiver2 = new Matrix(3,1,{x_satellite+global_L,y_satellite,global_height_satellite});
    Matrix* P_receiver3 = new Matrix(3,1,{x_satellite,y_satellite+global_l,global_height_satellite});
    Matrix* P_receiver4 = new Matrix(3,1,{x_satellite,y_satellite,global_height_satellite + 1});
    std::vector<Matrix*> Points_receiver = {P_receiver1,P_receiver2,P_receiver3,P_receiver4};

    /* Shape of the beam */
    Matrix DirectionRays = Matrix(2,1,{global_angle_phi,M_PI/2-global_angle_theta});
    Beamforming* DiagramBeam = new Beamforming("sinc",global_L,global_l,global_precision_beamforming,global_wavelength,DirectionRays);

    Signal* signal_receiver = new Signal(global_samples_measured,global_sample_rate,global_begin_measurement);
    Object* receiver = env.add_parallelepiped(Points_receiver,'n',false,'r',false,nullptr,nullptr,signal_receiver);
    
    Matrix* Ptransmitter = new Matrix(3,1,{x_satellite+global_L/2,y_satellite+global_l/2,global_height_satellite - 1});
    std::vector<Matrix*> Points_transmitter = {Ptransmitter};
    std::vector<Matrix> Faces_transmitter = {};
    Object* trans = env.add_object(Points_transmitter,Faces_transmitter,'n',false,'t',false,DiagramBeam,Ptransmitter,impulsion);

    /* Different time instant */
    int max_time = 100;
    float step_movement = 3;
    float length_synthetic = 100;

    Matrix image_raw_matched_filter = Matrix(max_time, global_samples_chirp + global_samples_measured - 1);
    Matrix image_raw = Matrix(max_time, global_samples_measured);

    //std::cout<<int(global_sample_rate*global_max_time_chirp) + int(global_sample_rate*global_seconds_per_instant)-1<<'\n';
    //std::cout<<signal_receiver->get_real_part().get_cols()<<' '<<impulsion->get_real_part().get_cols()<<'\n';

    std::vector<Signal> Signal_raw;

    std::cout<<"Raytracing"<<'\n';
    for(int time = 0;time<max_time;++time){
        /* Progress bar */
        float percent = 100.0*(time+1)/max_time;
        int barWidth = 70;
        std::cout << "[";
        int pos = barWidth * percent/100;
        for (int i = 0; i < barWidth; ++i) {
            if (i < pos) std::cout << "=";
            else if (i == pos) std::cout << ">";
            else std::cout << " ";
        }
        std::cout << "] " << int(percent) << " %\r";
        std::cout.flush();

        /* Raytracing */
        env.Raytracing(global_n_rays,time,max_time);
        Signal_raw.push_back(*signal_receiver);
        image_raw.change_row(time,signal_receiver->get_amplitude());
        signal_receiver->set_to_zero();

        /* Movement */
        Matrix movement = Matrix(3,1,{0,step_movement,0});
        receiver->move_object('t',movement);
        trans->move_object('t',movement);
    }
    std::cout << '\n';

    Signal chirp_copy = *impulsion;
    chirp_copy.H();
    chirp_copy.reverse_order();

    std::cout<<"Matched Filter"<<'\n';
    for (int i = 0; i<Signal_raw.size(); i++){
        Signal & signal_raw = Signal_raw[i];
        /* Progress bar */
        float percent = 100.0*(i+1)/Signal_raw.size();
        int barWidth = 70;
        std::cout << "[";
        int pos = barWidth*percent/100;
        for (int i = 0; i < barWidth; ++i) {
            if (i < pos) std::cout << "=";
            else if (i == pos) std::cout << ">";
            else std::cout << " ";
        }
        std::cout << "] " << int(percent) << " %\r";
        std::cout.flush();
        
        Signal filtered_signal = convolution(signal_raw,chirp_copy);

        filtered_signal.save_signal("./Images/Raytracing/matched_filter.txt");
        signal_raw.save_signal("./Images/Raytracing/signal_received.txt");

        image_raw_matched_filter.change_row(i,filtered_signal.get_amplitude());
    }
    image_raw_matched_filter.save_matrix("./Images/Raytracing/image_raw_matched_filter.txt");
    image_raw.save_matrix("./Images/Raytracing/image_raw.txt");
    std::cout<<'\n'<<"Synthesis"<<'\n';
    Matrix image_synthesis = synthesis(image_raw_matched_filter,step_movement,length_synthetic,global_height_satellite);
    image_synthesis.save_matrix("./Images/Raytracing/image_synthesis.txt");
    image_raw.save_matrix("./Images/Raytracing/image_raw.txt");

    env.close_visualize();
    std::cout<<"Finished"<<'\n';
    return 0;
}