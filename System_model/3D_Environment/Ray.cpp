#ifndef RAY_CPP
#define RAY_CPP
#include "Ray.h"
#include "Object.h"

bool Ray::new_origin_and_direction(){
    mOrigin = mTempCollision;
    mListCollisions.push_back(mOrigin);
    // mDirection = 2*mTempTangent-(pow(norm(mTempTangent),2)/scalar_prod(mDirection,mTempTangent))*mDirection;
    mDirection = -1*mDirection;
    mDistance = mDistance+mTempDistance;
    /*mIntensity = 1;*/
    mPower = mPower/(pow(mDistance,2)*4*M_PI);
    if(mReached_receiver){
        mEnv->add_to_map_ray(mListCollisions,mTime_step);
        mReceiver->received_signal(this);
        return false;
    }
    if(mTempDistance<LONG_MAX and mPower>global_min_power_ray){
        mTempDistance = LONG_MAX;
        return true;
    }
    return false;
};

bool Ray::new_shortest_distance(float new_dist, Object* object){
    if (new_dist<mTempDistance){
        if ((*object).get_type() == 'r'){
            mReached_receiver = true;
            mReceiver = object;
        }
        else{
            mReached_receiver=false;
        }
        mTempDistance = new_dist;
        return true;};
    return false;
};

#endif
