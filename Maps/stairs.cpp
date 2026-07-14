#ifndef STAIRS
#define STAIRS

#include "../System_model/3D_Environment/Env_3D.h"
#include "../Matrix/fonctions_matrix.h"
#include <vector>
#include <list>
#include <cmath>
#include <iostream>
#include <fstream>
#include <random>

void Env_3D::stairs(const bool visualize){
    // Define the range for random positions and dimensions
    float min_x = 0;
    float max_x = 2000;
    float min_y = 0;
    float max_y = 100;
    float min_z = 0;
    float max_z = 0.01;

    /* First the ground, a square */
    Matrix* Pground1 = new Matrix(3,1,{min_x,min_y,min_z});
    Matrix* Pground2 = new Matrix(3,1,{max_x,min_y,min_z});
    Matrix* Pground3 = new Matrix(3,1,{min_x,max_y,min_z});
    Matrix* Pground4 = new Matrix(3,1,{min_x,min_y,max_z});
    std::vector<Matrix*> PointsGrounds = {Pground1,Pground2,Pground3,Pground4};
    add_parallelepiped(PointsGrounds,'n',false,'n',visualize);

    min_x = 0;
    max_x = 2000;
    min_y = 100;
    max_y = 200;
    min_z = 0;
    max_z = 0.01;

    /* First the ground, a square */
    Matrix* Pground5 = new Matrix(3,1,{min_x,min_y,min_z});
    Matrix* Pground6 = new Matrix(3,1,{max_x,min_y,min_z});
    Matrix* Pground7 = new Matrix(3,1,{min_x,max_y,min_z});
    Matrix* Pground8 = new Matrix(3,1,{min_x,min_y,max_z});
    std::vector<Matrix*> PointsGrounds2 = {Pground5,Pground6,Pground7,Pground8};
    add_parallelepiped(PointsGrounds2,'n',false,'n',visualize);

    min_x = 0;
    max_x = 2000;
    min_y = 200;
    max_y = 300;
    min_z = 0;
    max_z = 0.01;

    /* First the ground, a square */
    Matrix* Pground9 = new Matrix(3,1,{min_x,min_y,min_z});
    Matrix* Pground10 = new Matrix(3,1,{max_x,min_y,min_z});
    Matrix* Pground11 = new Matrix(3,1,{min_x,max_y,min_z});
    Matrix* Pground12 = new Matrix(3,1,{min_x,min_y,max_z});
    std::vector<Matrix*> PointsGrounds3 = {Pground9,Pground10,Pground11,Pground12};
    add_parallelepiped(PointsGrounds3,'n',false,'n',visualize);

};

#endif