#include "../../Matrix/fonctions_matrix.h"
#include "../../parameters.h"

std::vector<Matrix*> improved_synthesis(Matrix raw_image, float time_begin_image, float time_seconds_image, Matrix positions_receiver, std::vector<int> number_points_per_dimension, std::vector<float> min_and_max){
    std::vector<Matrix*> result = {};
    float d_max = 0;
    int rows = raw_image.get_rows();
    int cols = raw_image.get_cols();
    float delta_x = (min_and_max[1]-min_and_max[0])/number_points_per_dimension[0];
    float delta_y = (min_and_max[3]-min_and_max[2])/number_points_per_dimension[1];
    float delta_z = (min_and_max[5]-min_and_max[4])/number_points_per_dimension[2];
    for(int intz = 0; intz<number_points_per_dimension[2];intz++){
        Matrix* Z = new Matrix(number_points_per_dimension[0],number_points_per_dimension[1]);
        result.push_back(Z);
        for(int intx = 0; intx<number_points_per_dimension[0];intx++){
            for(int inty = 0; inty<number_points_per_dimension[1];inty++){
                float x = min_and_max[0] + delta_x*intx;
                float y = min_and_max[2] + delta_y*inty;
                float z = min_and_max[4] + delta_z*intz;
                for(int i = 0;i<rows;i++){
                    float x_receiver = positions_receiver(i,0);
                    float y_receiver = positions_receiver(i,1);
                    float z_receiver = positions_receiver(i,2);

                    float d = sqrt(pow(x-x_receiver,2) + pow(y-y_receiver,2) + pow(z-z_receiver,2));
                    int t = floor((2.0*d/global_c-time_begin_image)/time_seconds_image*cols);
                    if (0<t && t<cols){
                        (*Z)(intx,inty) += raw_image(i,t);
                    }
                }
            }
        }
    }
    return result;
}

Matrix synthesis(Matrix raw_image, float step, float length_synthetic,float distance_antenna){
    int rows = raw_image.get_rows();
    int cols = raw_image.get_cols();
    float step_j = global_c/global_sample_rate;
    Matrix image_synthesised = Matrix(rows,cols);
    for(int i = 0; i<rows;i++){
        for(int j = 0; j<cols;j++){
            float sum = 0;
            for(int n = int(-length_synthetic/step/2) ; n<int(length_synthetic/step/2);n++){
                if(i + n>0 && i + n<rows && j + int(pow(n*step,2)/2/distance_antenna/step_j)<cols){
                    int new_i = i + n;
                    int new_j = j + int(pow(n*step,2)/2/distance_antenna/step_j);
                    sum = sum + raw_image(new_i,new_j);
                }
            }
            image_synthesised(i,j) = sum;
        }
    }
    return image_synthesised;
}