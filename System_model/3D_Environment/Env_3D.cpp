#ifndef ENV_3D_CPP
#define ENV_3D_CPP
#include "../../Matrix/fonctions_matrix.h"
#include "Env_3D.h"
#include "Object.h"
#include "Ray.h"
#include "Face_2D.h"

void Env_3D::propagate(Ray &ray)
{
    /* While there are still collisions and the intensity of the ray is high enough keep propagating */
    bool collision = true;
    while (collision){
        for (Object* obj : mAll_Objects){
            obj->collision(ray);
        }
        collision = ray.new_origin_and_direction(); /* origin and direction and intensity change and return true if a collision happened and it is not a receiver and the intensity of the ray is high enough */
    }
};

void Env_3D::Raytracing(int n_rays,int time_step,int max_time_step)
{
    /* Function that creates rays and propagates them */
    for(Transmitter * trans : mTransmitters){
        std::list<Ray> All_rays = trans->create_rays(n_rays,time_step);
        float rays_finished = 0;
        for(Ray& ray : All_rays){
            propagate(ray);
        }
    }
};

Object* Env_3D::add_object(std::vector<Matrix*> Vertices, std::vector<Matrix>& IndexFaces, const char material, const bool movable, const char type_object, const bool visualize, Beamforming* DiagramBeam, Matrix* OriginRays, Signal* Impulsion)
{
    std::vector<Matrix *> Addresses_vertices;
    Addresses_vertices.reserve(Vertices.size());
    for(Matrix * vertice : Vertices){
        mAll_Vertices.push_back(vertice);
        Addresses_vertices.push_back(vertice);
    }
    std::vector<Face_2D *> Addresses_faces;
    Addresses_faces.reserve(IndexFaces.size());
    for (Matrix const& vertice : IndexFaces){
        Face_2D* Face = new Face_2D(Addresses_vertices[vertice(0,0)], Addresses_vertices[vertice(1,0)], Addresses_vertices[vertice(2,0)]);
        /* Appends the face to Env_3D and appends the address to the object we create */
        mAll_Faces.push_back(Face);
        Addresses_faces.push_back(Face);
    }

    if (type_object=='t'){
        Transmitter *trans = new Transmitter(Addresses_vertices, Addresses_faces, material, movable, this, DiagramBeam, OriginRays, Impulsion);
        mAll_Objects.push_back(trans);
        mTransmitters.push_back(trans);
        if (visualize){
            add_to_map_object(*trans);
        } 
        std::cout<<"transmitter added"<<'\n';
        return trans;
    }
    if (type_object=='r'){
        Receiver *rec = new Receiver(Addresses_vertices, Addresses_faces, material, movable, this, Impulsion);
        mAll_Objects.push_back(rec);
        if (visualize){
            add_to_map_object(*rec);
        }
        std::cout<<"receiver added"<<'\n';
        return rec;
    }
    Object *new_object = new Object(Addresses_vertices, Addresses_faces, material, movable, this);
    mAll_Objects.push_back(new_object);
    if (visualize){
        add_to_map_object(*new_object);
    }
    std::cout<<"object added"<<'\n';
    return new_object;
};

Object* Env_3D::add_parallelepiped(std::vector<Matrix*> positions, const char material, const bool movable, const char type_object, const bool visualize, Beamforming* DiagramBeam, Matrix* OriginRays, Signal* Impulsion)
{
   /* Adds an object that is a parallelepiped, it only needs 4 vertices to be defined */
   Matrix* P1 = positions[0];
   Matrix* P2 = positions[1];
   Matrix* P4 = positions[2];
   Matrix* P5 = positions[3];
   Matrix* P3 = new Matrix(*P4+*P2-*P1);
   Matrix* P6 = new Matrix(*P2+*P5-*P1);
   Matrix* P7 = new Matrix(*P3+*P5-*P1);
   Matrix* P8 = new Matrix(*P4+*P5-*P1);

   std::vector<Matrix*> Vertices = {P1,P2,P3,P4,P5,P6,P7,P8};

   Matrix F1 = Matrix(3,1,{0,1,2});
   Matrix F2 = Matrix(3,1,{2,3,0});
   Matrix F3 = Matrix(3,1,{4,5,6});
   Matrix F4 = Matrix(3,1,{6,7,4});
   Matrix F5 = Matrix(3,1,{0,1,5});
   Matrix F6 = Matrix(3,1,{5,4,0});
   Matrix F7 = Matrix(3,1,{1,2,6});
   Matrix F8 = Matrix(3,1,{6,5,1});
   Matrix F9 = Matrix(3,1,{2,3,7});
   Matrix F10 = Matrix(3,1,{7,6,2});
   Matrix F11 = Matrix(3,1,{3,0,4});
   Matrix F12 = Matrix(3,1,{4,7,3});
   std::vector<Matrix> IndexFaces = {F1,F2,F3,F4,F5,F6,F7,F8,F9,F10,F11,F12};

   return add_object(Vertices, IndexFaces, material, movable, type_object, visualize,DiagramBeam, OriginRays, Impulsion);
};

void Env_3D::add_to_map_object(Object object){
    /* Adds the object to the city map to plot */
    if (object.get_type()=='n')
        mOutf << "Object ";
    if (object.get_type()=='r')
        mOutf << "Receiver ";
    if (object.get_type()=='t')
        mOutf << "Transmitter ";

    std::vector<Face_2D *> faces = object.getfaces();
    for (Face_2D *face: faces){
        mOutf << (*face).P1()(0,0) << ' ';
        mOutf << (*face).P1()(1,0) << ' ';
        mOutf << (*face).P1()(2,0) << ' ';
        mOutf << (*face).P2()(0,0) << ' ';
        mOutf << (*face).P2()(1,0) << ' ';
        mOutf << (*face).P2()(2,0) << ' ';
        mOutf << (*face).P3()(0,0) << ' ';
        mOutf << (*face).P3()(1,0) << ' ';
        mOutf << (*face).P3()(2,0) << ' ';
        mOutf << (*face).P1()(0,0) << ' ';
        mOutf << (*face).P1()(1,0) << ' ';
        mOutf << (*face).P1()(2,0) << ' ';
    }
    mOutf << '\n';
};

void Env_3D::add_to_map_ray(std::list<Matrix> list_collision_ray, int time_step){
    /* Adds the rays the city map to plot */
    mOutf << "Ray "<< time_step <<" ";
    for (Matrix const& point_collision: list_collision_ray){
        mOutf << point_collision(0,0) << ' ';
        mOutf << point_collision(1,0) << ' ';
        mOutf << point_collision(2,0) << ' ';
    }
    mOutf << '\n';
};

#endif