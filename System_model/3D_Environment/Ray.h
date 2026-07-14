#ifndef RAY_H
#define RAY_H
#include <list>
#include "../../Matrix/fonctions_matrix.h"
#include "../../Algorithms/Signal/Signal.h"
#include "../../parameters.h"
#include "Env_3D.h"

class Ray
{
private:
    float mPower = 1;
    float mDistance = 0;
    Matrix mOrigin;
    Matrix mDirection;
    Matrix mTempTangent = Matrix(3,1);
    Matrix mTempCollision = Matrix(3,1);
    std::list<Matrix> mListCollisions;
    float mTempDistance = LONG_MAX;
    bool mReached_receiver = false;
    Object* mReceiver;
    Env_3D *const mEnv;
    Signal* mImpulsion;
    int mTime_step;
public:
    Ray(Matrix Origin, Matrix Direction, Env_3D *const env, Signal* Impulsion, int time_step = 0):mOrigin(Origin),mDirection(Direction),mListCollisions({Origin}),mEnv(env),mImpulsion(Impulsion),mTime_step(time_step){};
    float get_power() const {return mPower;}
    Matrix get_origin() const {return mOrigin;}
    Matrix get_direction() const {return mDirection;}
    bool new_shortest_distance(float new_dist, Object* object);
    void set_temp_collision(Matrix intersection_face_ray){mTempCollision = intersection_face_ray;}
    void set_temp_tang(Matrix tang){mTempTangent = tang;}
    bool new_origin_and_direction();
    Signal* get_signal(){return mImpulsion;};
    float get_distance(){return mDistance;};
    void set_time_step(int new_time){mTime_step=new_time;};
};

#endif