#ifndef OBJECT_CPP
#define OBJECT_CPP
#include "../../parameters.h"
#include "Object.h"
#include "Face_2D.h"
#include <random>

void Object::collision(Ray &ray)
{
    /* if there is a collision between the ray and the object stores the point of collision as well as the tangent and distance in ray as temporary_collision and temp_tangent and distance */
    for(Face_2D* face : mFaces){
        /* First compute the intersection between the ray and each plane */
        float new_offset = (*face).offset() + scalar_prod((*face).get_normal(),ray.get_origin());
        float other_offset = scalar_prod((*face).get_normal(),ray.get_direction());
        if (other_offset != 0){
            Matrix intersection_face_ray = -(new_offset/other_offset)*ray.get_direction()+ray.get_origin();
            /* Checks that the direction of the ray is correct */
            float direction = scalar_prod(ray.get_direction(),intersection_face_ray-ray.get_origin());
            if (0<direction){
                /* Then check if the intersection is inside the triangle 
                which means intersection_face_ray-P1 = lambda1*(P2-P1)+lambda2*(P3-P1),
                with 0<lambda1+lambda2<1, and 0<lambda1<1 and and 0<lambda2<1
                By computing <intersection_face_ray-P1,P2-P1> and <intersection_face_ray-P1,P3-P1> we obtain a system, and by solving the system we find lambda1, lambda2 and check that 0<lambda1+lambda2<1 and 0<lambda1<1 and and 0<lambda2<1*/
                float sc1 = scalar_prod(intersection_face_ray-(*face).P1(),(*face).P2()-(*face).P1());
                float sc2 = scalar_prod(intersection_face_ray-(*face).P1(),(*face).P3()-(*face).P1());
                float lambda1 = (sc1*(*face).SquaredNormSecondVector() - sc2*(*face).ScalarProductVectors())/((*face).SquaredNormSecondVector()*(*face).SquaredNormFirstVector()-pow((*face).ScalarProductVectors(),2));
                float lambda2 = (sc2*(*face).SquaredNormFirstVector() - sc1*(*face).ScalarProductVectors())/((*face).SquaredNormSecondVector()*(*face).SquaredNormFirstVector()-pow((*face).ScalarProductVectors(),2));

                if (0<lambda1 and lambda1<1 and 0<lambda2 and lambda2<1 and 0<lambda1+lambda2 and lambda1+lambda2<1){
                    /* If it is the closest point that this ray collided with adds it */
                    if (ray.new_shortest_distance(norm(intersection_face_ray-ray.get_origin()),this)){
                        ray.set_temp_collision(intersection_face_ray);
                        ray.set_temp_tang((*face).get_normal());
                    };
                };
            };
        };
    };
};

std::list<Ray> Transmitter::create_rays(int n_rays,int time_step)
{
    Matrix diagram = mDiagramBeam->get_beamforming();
    /* Accept/Reject sampling to generate rays according to the beam pattern */
    std::random_device rd; 
    std::mt19937 gen(rd()); 
    std::uniform_int_distribution<> distrib_theta(0, diagram.get_rows()-1);
    std::uniform_int_distribution<> distrib_phi(0, diagram.get_cols()-1);

    /* We need the maximum value in the beam pattern for the accept/reject algorithm */
    float max_beam_pattern = 0;
    for(int theta=0;theta<diagram.get_rows();theta++){
        for(int phi=0;phi<diagram.get_cols();phi++){
            if (abs(diagram(theta,phi))>max_beam_pattern){
                max_beam_pattern = abs(diagram(theta,phi));
            }
        }
    }

    std::ofstream outf("./Images/Raytracing/beam_pattern.txt");
    std::list<Ray> rays = {};

    int n_accepted_rays = 0;
    while (n_accepted_rays<n_rays){
        float unif_theta = distrib_theta(gen);
        float unif_phi = distrib_phi(gen);

        float unif_sample = distrib_theta(gen);
        if (unif_sample/diagram.get_rows() < abs(diagram(unif_theta,unif_phi))/max_beam_pattern){
            /* Accepts the ray */
            n_accepted_rays++;
            float theta_radian = mDiagramBeam->get_min_theta() + (mDiagramBeam->get_max_theta()-mDiagramBeam->get_min_theta())*unif_theta/diagram.get_rows();
            float phi_radian = mDiagramBeam->get_min_phi() + (mDiagramBeam->get_max_phi()-mDiagramBeam->get_min_phi())*unif_phi/diagram.get_cols();
            Matrix direction = Matrix(3,1,{sin(theta_radian)*cos(phi_radian),sin(theta_radian)*sin(phi_radian),cos(theta_radian)});
            /* Rotate it to point at the correct direction */
            float theta = mDiagramBeam->get_direction()(1,0);
            Matrix Rotation_y = Matrix(3,3,{std::cos(theta),0,std::sin(theta),0,1,0,-std::sin(theta),0,std::cos(theta)});
            direction = Rotation_y*direction;
            float phi = mDiagramBeam->get_direction()(0,0);
            Matrix Rotation_z = Matrix(3,3,{std::cos(phi),-std::sin(phi),0,std::sin(phi),std::cos(theta),0,0,0,1});
            direction = Rotation_z*direction;
            Ray ray = Ray(*mOriginRays,direction,get_adress_env(),mImpulsion,time_step);
            outf << direction(0,0) << " " << direction(1,0) << " " << direction(2,0) << '\n';
            rays.push_back(ray);
        }
    }
    /*
    float theta_radian = mDiagramBeam->get_min_theta();
    float phi_radian = mDiagramBeam->get_min_phi();
    Matrix direction = Matrix(3,1,{sin(theta_radian)*cos(phi_radian),sin(theta_radian)*sin(phi_radian),cos(theta_radian)});
    Ray ray = Ray(*mOriginRays,direction,get_adress_env(),mImpulsion);
    rays.push_back(ray);

    float theta_radian2 = mDiagramBeam->get_max_theta();
    float phi_radian2 = mDiagramBeam->get_min_phi();
    Matrix direction2 = Matrix(3,1,{sin(theta_radian2)*cos(phi_radian2),sin(theta_radian2)*sin(phi_radian2),cos(theta_radian2)});
    Ray ray2 = Ray(*mOriginRays,direction2,get_adress_env(),mImpulsion);
    rays.push_back(ray2);

    float theta_radian3 = mDiagramBeam->get_max_theta();
    float phi_radian3 = mDiagramBeam->get_max_phi();
    Matrix direction3 = Matrix(3,1,{sin(theta_radian3)*cos(phi_radian3),sin(theta_radian3)*sin(phi_radian3),cos(theta_radian3)});
    Ray ray3 = Ray(*mOriginRays,direction3,get_adress_env(),mImpulsion);
    rays.push_back(ray3);

    float theta_radian4 = mDiagramBeam->get_min_theta();
    float phi_radian4 = mDiagramBeam->get_max_phi();
    Matrix direction4 = Matrix(3,1,{sin(theta_radian4)*cos(phi_radian4),sin(theta_radian4)*sin(phi_radian4),cos(theta_radian4)});
    Ray ray4 = Ray(*mOriginRays,direction4,get_adress_env(),mImpulsion);
    rays.push_back(ray4);
    */

    outf.close();
    return rays;
};

void Object::move_object(char type_movement,Matrix movement){
    /* Either translation or rotation */
    if (type_movement=='t'){
        for(Matrix* vertix : mVertices){
            *vertix = *vertix + movement;
        };
        for(Face_2D* face : mFaces){
            (*face).compute_face_from_vertices();
        };
    }
}
void Receiver::received_signal(Ray* ray){
    /* We add to the receiver the signal from the ray that touched it*/
    mSignal->add(ray->get_signal(),ray->get_distance()/global_c);
}

#endif