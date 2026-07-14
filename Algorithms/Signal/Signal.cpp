#ifndef SIGNAL_CPP
#define SIGNAL_CPP
#include <cmath>
#include "./Signal.h"

Signal* chirp(int n_samples, float sampling_rate, float K , float A) {
    Matrix real_part = Matrix(1, n_samples);
    Matrix imag_part = Matrix(1, n_samples);
    Signal* signal = new Signal(n_samples, sampling_rate);
    for(int i = 0; i < n_samples; ++i){
        float t = (float)i/sampling_rate;
        float f = K*t;
        signal->set_real_part(A * cos(2*M_PI*f*t),i);
        signal->set_imag_part(A * sin(2*M_PI*f*t),i);
    }
    return signal;
};

void Signal::save_signal(const char * name_file){
    std::ofstream outf;
    outf.open(name_file);
    for(int t = 0;t<mSamples;t++){
        float time = (float)t/mReal_part.get_cols()*(mSeconds)+ mBeginning;
        outf << time << ' ' <<mReal_part(0,t) << ' ' << mImag_part(0,t) << '\n';
    }
    outf.close();
};

Signal convolution(const Signal& sig1, const Signal& sig2) {
    assert(sig1.get_sampling_rate() == sig2.get_sampling_rate());
    int N1 = sig1.get_samples();
    int N2 = sig2.get_samples();
    int N_out = N1 + N2 - 1;
    Signal result = Signal(N_out, sig1.get_sampling_rate(),sig1.get_beginning()+sig2.get_beginning());
    Matrix real_part = Matrix(1, N_out);
    Matrix imag_part = Matrix(1, N_out);
    for (int n = 0; n < N_out; ++n) {
        float real_sum = 0.0;
        float imag_sum = 0.0;
        for (int k = std::max(0,n-N2+1); k < std::min(n,N1); ++k) {
            int i = n - k;
            float real1 = sig1.get_real_part()(0, k);
            float real2 = sig2.get_real_part()(0, i);
            float imag1 = sig1.get_imag_part()(0, k);
            float imag2 = sig2.get_imag_part()(0, i);

            real_sum += real1*real2 - imag1*imag2;
            imag_sum += real1*imag2 + imag1*real2;
            
            /*
            if(real_sum>pow(10,5)){
                std::cout<<N1<<' '<<N2<<'\n';
                std::cout<<std::max(0,n-N2)<<' '<<std::min(n,N1)<<'\n';
                std::cout<<i<<' '<<k<<'\n';
                std::cout<<real_sum<<'\n';
                std::cout<<real1<< ' '<<real2<< ' '<<imag1<< ' '<<imag2<< '\n';
            }
            */
        }
        result.set_real_part(real_sum,n);
        result.set_imag_part(real_sum,n);
    }
    return result;
};

void Signal::H() {
    for (int i = 0; i < mSamples; ++i) {
        mImag_part(0, i) = -mImag_part(0, i);
    }
}

void Signal::reverse_order() {
    int n = mSamples;
    for (int i = 0; i < n / 2; ++i) {
        std::swap(mReal_part(0, i), mReal_part(0, n - i - 1));
        std::swap(mImag_part(0, i), mImag_part(0, n - i - 1));
    }
    mBeginning = -(mSeconds+mBeginning);
}

#endif