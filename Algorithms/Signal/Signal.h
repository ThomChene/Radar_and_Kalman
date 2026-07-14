#ifndef SIGNAL_H
#define SIGNAL_H

#include <fstream>
#include <iostream>
#include "../../Matrix/fonctions_matrix.h"

class Signal{
    private:
        Matrix mReal_part;
        Matrix mImag_part;
        float mSampling_rate;
        float mSeconds;
        float mBeginning;
        int mSamples;
    public:
        Signal(int n_samples=0, float sampling_rate=0, float beginning=0) : mSampling_rate(sampling_rate), mSeconds(n_samples/sampling_rate), mReal_part(1, n_samples), mImag_part(1, n_samples), mBeginning(beginning),mSamples(n_samples) {};
        Matrix get_real_part()const{return mReal_part;};
        Matrix get_imag_part()const{return mImag_part;};
        void H(); // Complex conjugate
        void reverse_order(); // To use for the matched filter
        float get_sampling_rate()const{return mSampling_rate;};
        float get_seconds()const{return mSeconds;};
        int get_samples()const{return mSamples;};
        float get_beginning()const{return mBeginning;};
        void set_real_part(float real_part,int i){mReal_part(0,i) = real_part;};
        void set_imag_part(float imag_part,int i){mImag_part(0,i) = imag_part;};
        Matrix get_amplitude(){
            Matrix amplitude(1,mSampling_rate*mSeconds);
            for(int i=0; i<mReal_part.get_cols();i++){
                amplitude(0,i) = sqrt(pow(mReal_part(0,i),2) + pow(mImag_part(0,i),2));
            }
            return amplitude;
        };
        Matrix get_phase(){
            Matrix amplitude = get_amplitude();
            Matrix phase(1,mSampling_rate*mSeconds);
            for(int i=0; i<mReal_part.get_cols();i++){
                phase(0,i) = std::acos(mReal_part(0,i)/amplitude(0,i));
            }
            return phase;
        };
        void add(Signal* signal, float time_shift);
        void set_to_zero(){
            mReal_part = Matrix(1, mSamples);
            mImag_part = Matrix(1, mSamples);
        }
        void save_signal(const char * name_file = "./Images/Raytracing/signal.txt");
};

void Signal::add(Signal* signal,float time_shift){
    assert(mSampling_rate==signal->get_sampling_rate());
    float beginning_signal = signal->get_beginning()+time_shift;
    float end_signal = beginning_signal+signal->get_seconds();
    int diff_time = int((mBeginning-beginning_signal)*mSampling_rate);
    /*
    std::cout<<"Beginning receiver: "<<mBeginning<<' '<<mBeginning+mSeconds<<'\n';
    std::cout<<"Beginning received: "<<beginning_signal<<' '<<end_signal<<'\n';
    std::cout<<"From: "<<-diff_time<<" to "<<std::min(int(mReal_part.get_cols()),int((end_signal-mBeginning)*mSampling_rate))<<'\n';
    */
    /* First scenario: Either
    Ray: beginning_signal-----------end_signal
    Receiver:            mBeginning--------------mBeginning+mSeconds

    Or

    Ray: beginning_signal--------------------------------------end_signal
    Receiver:            mBeginning------mBeginning+mSeconds

    Or

    Ray: beginning_signal-----end_signal
    Receiver:                            mBeginning-----mBeginning+mSeconds
    */
    if (diff_time>=0){
        for(int t = 0; t<std::min(int((end_signal - mBeginning)*mSampling_rate),int(mReal_part.get_cols())); t++){
            mReal_part(0,t) = mReal_part(0,t) + signal->get_real_part()(0,t+diff_time);
            mImag_part(0,t) = mImag_part(0,t) + signal->get_imag_part()(0,t+diff_time);
        }
    }

    /* Second scenario: Either
    Ray:                beginning_signal--------------------end_signal
    Receiver: mBeginning----------------mBeginning+mSeconds

    Or

    Ray:                 beginning_signal-----end_signal
    Receiver: mBeginning-------------------------------------mBeginning+mSeconds

    Or

    Ray:                                        beginning_signal---end_signal
    Receiver: mBeginning---mBeginning+mSeconds
    */

    else{
        for(int t = -diff_time; t<std::min(int(mReal_part.get_cols()),int((end_signal-mBeginning)*mSampling_rate)); t++){
            mReal_part(0,t) = mReal_part(0,t) + signal->get_real_part()(0,t+diff_time);
            mImag_part(0,t) = mImag_part(0,t) + signal->get_imag_part()(0,t+diff_time);
        }
    }
};

#endif