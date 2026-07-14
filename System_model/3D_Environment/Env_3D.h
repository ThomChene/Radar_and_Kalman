#ifndef ENV_3D_H
#define ENV_3D_H
#include <vector>
#include <list>
#include <fstream>
#include <iostream>
#include "../../Algorithms/Beamforming/beamforming.cpp"
#include "../../Algorithms/Signal/Signal.h"
#include "../../Algorithms/Signal/Signal.cpp"
#include "../../Matrix/fonctions_matrix.h"
#include "../../parameters.h"

class Object;
class Transmitter;
class Receiver;
class Face_2D;
class Ray;

class Env_3D
{
private:
    std::vector<Object*> mAll_Objects; /* Contains pointers to all Objects */
    std::vector<Matrix*> mAll_Vertices; /* Contains pointers to all Vertices */
    std::vector<Face_2D*> mAll_Faces; /* Contains pointers to all Faces */
    std::vector<Transmitter*> mTransmitters; /* Contains pointers to all Transmitters */
    std::ofstream mOutf;
public:
    Env_3D(const char * name = "./Images/Raytracing/city.txt"){
        mOutf.open(name);
    };
    /* To build the map */
    void random_city(const bool visualize);
    void stairs(const bool visualize);
    Object* add_object(std::vector<Matrix*> Vertices, std::vector<Matrix>& IndexFaces, const char material, const bool movable, const char type_object, const bool visualize, Beamforming* DiagramBeam, Matrix* OriginRays, Signal* Impulsion);
    Object* add_parallelepiped(std::vector<Matrix*> Vertices, const char material, const bool movable, const char type_object, const bool visualize, Beamforming* DiagramBeam = nullptr, Matrix* OriginRays = nullptr, Signal* Impulsion = nullptr);

    /* To run Raytracing */
    void propagate(Ray& ray);
    void Raytracing(int n_rays,int time_step, int max_time_step);

    /* To plot */
    void add_to_map_ray(std::list<Matrix> list_collision_ray, int time_step);
    void add_to_map_object(Object object);
    void close_visualize(){mOutf.close();};
};

#endif