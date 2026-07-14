#ifndef OBJECT_H
#define OBJECT_H

#include "../../Matrix/fonctions_matrix.h"
#include "../../parameters.h"
#include "../../Algorithms/Signal/Signal.h"
#include "../../Algorithms/Beamforming/beamforming.cpp"
#include "Ray.h"
#include "Face_2D.h"
#include "Env_3D.h"

class Object
{
/* Is a group of vertices and faces that we can move (if movable is true)
Only contains pointers to the vertices and faces that are stored in Env_3D */
private:
    std::vector<Matrix *> mVertices;
    std::vector<Face_2D *> mFaces;
    const char mMaterial;
    const bool mMovable;
    Env_3D *const mEnv;
public:
    Object(std::vector<Matrix *> Vertices, std::vector<Face_2D *> Faces, const char Material, const bool movable, Env_3D *const env):
    mVertices(Vertices), mFaces(Faces), mMaterial(Material), mMovable(movable),mEnv(env){
};
    void collision(Ray &ray);
    std::vector<Matrix *> getvertices(){return mVertices;};
    std::vector<Face_2D *> getfaces(){return mFaces;};
    Env_3D *const get_adress_env()const{return mEnv;};
    void move_object(char type_movement,Matrix movement);
    virtual char get_type()const{return 'n';};
    virtual void received_signal(Ray* ray){}; /* Only a receiver does something when it receives a signal */
    virtual Signal* get_signal(){return nullptr;};
};

class Transmitter: public Object
{
private:
    Beamforming* mDiagramBeam;
    Matrix* mOriginRays;
    Signal* mImpulsion;
public:
    Transmitter(std::vector<Matrix *> Vertices, std::vector<Face_2D *> Faces, const char Material, const bool movable, Env_3D *const env, Beamforming* DiagramBeam, Matrix* OriginRays, Signal* Impulsion):Object(Vertices,Faces,Material,movable,env),mDiagramBeam(DiagramBeam),mOriginRays(OriginRays),mImpulsion(Impulsion){};
    std::list<Ray> create_rays(int n_rays, int time_step);
    char get_type()const override{return 't';};
};

class Receiver: public Object
{
private:
    Signal* mSignal;
public:
    Receiver(std::vector<Matrix *> Vertices, std::vector<Face_2D *> Faces, const char Material, const bool movable, Env_3D *const env, Signal* signal):Object(Vertices,Faces,Material,movable,env),mSignal(signal){};
    void received_signal(Ray* ray) override;
    Signal* get_signal() override {return mSignal;};
    char get_type()const override{return 'r';};
};
#endif