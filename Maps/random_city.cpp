#ifndef RANDOM_CITY_CPP
#define RANDOM_CITY_CPP

#include "../System_model/3D_Environment/Env_3D.h"
#include "../Matrix/fonctions_matrix.h"
#include <vector>
#include <list>
#include <cmath>
#include <iostream>
#include <fstream>
#include <random>

void Env_3D::random_city(const bool visualize){
    // Define the range for random positions and dimensions
    float min_x = 0;
    float max_x = 2000;
    float min_y = 0;
    float max_y = 2000;
    float min_z = 0;
    float max_z = 0.01;

    // Define the range for random dimensions
    float min_length = 50;
    float max_length = 300;
    float min_width = 50;
    float max_width = 300;
    float min_height = 10;
    float max_height = 50;

    // Number of buildings to generate
    int num_buildings = 30;

    std::random_device rd;  // Will be used to obtain a seed for the random number engine
    std::mt19937 gen(rd()); // Standard mersenne_twister_engine seeded with rd()
    std::uniform_real_distribution<> dis_x(min_x, max_x);
    std::uniform_real_distribution<> dis_y(min_y, max_y);
    std::uniform_real_distribution<> dis_z(min_z, max_z);
    std::uniform_real_distribution<> dis_length(min_length, max_length);
    std::uniform_real_distribution<> dis_width(min_width, max_width);
    std::uniform_real_distribution<> dis_height(min_height, max_height);

    /* First the ground, a square */
    Matrix* Pground1 = new Matrix(3,1,{min_x,min_y,min_z});
    Matrix* Pground2 = new Matrix(3,1,{max_x,min_y,min_z});
    Matrix* Pground3 = new Matrix(3,1,{min_x,max_y,min_z});
    Matrix* Pground4 = new Matrix(3,1,{min_x,min_y,max_z});
    std::vector<Matrix*> PointsGrounds = {Pground1,Pground2,Pground3,Pground4};
    add_parallelepiped(PointsGrounds,'n',false,'n',visualize);
    
    for (int i = 0; i < num_buildings; ++i){
        float x = dis_x(gen);
        float y = dis_y(gen);
        float z = dis_z(gen);
        float length = dis_length(gen);
        float width = dis_width(gen);
        float height = dis_height(gen);

        // Define the vertices of the parallelepiped
        std::vector<Matrix*> points = {
            new Matrix(3, 1, {x - length / 2, y - width / 2, z}),
            new Matrix(3, 1, {x + length / 2, y - width / 2, z}),
            new Matrix(3, 1, {x - length / 2, y + width / 2, z}),
            new Matrix(3, 1, {x - length / 2, y - width / 2, z + height})
        };
    add_parallelepiped(points,'n',false,'n',visualize);
    };
};

#endif