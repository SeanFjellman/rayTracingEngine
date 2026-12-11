#ifndef TRIANGLE_H
#define TRIANGLE_H

#include "hittable.h"
#include "hittable_list.h"
#include "ray.h"
#include "rtweekend.h"
#include <cstddef>
#include <cstdio>
#include <cstdlib>
#include <memory>
#include <cmath>

//

class triangle : public hittable {
    public:
        //     triangle(const point3& pointA, const point3& pointB, const point3& pointC, std::shared_ptr<material> mat)
        //  : a(pointA), b(pointB), c(pointC), mat(mat){}

        triangle(const point3& pointA, const point3& pointB, const point3& pointC, std::shared_ptr<material> mat,
            const vec3 uv0 = vec3{0,0,0},
            const vec3 uv1 = vec3{1,0,0},
            const vec3 uv2 = vec3{0,1,0}

            )
         : a(pointA), b(pointB), c(pointC), mat(mat), uv0(uv0), uv1(uv1), uv2(uv2)

         {
            point3 min(
                std::fmin(std::fmin(a.x(), b.x()), c.x()),
                std::fmin(std::fmin(a.y(), b.y()), c.y()),
                std::fmin(std::fmin(a.z(), b.z()),c.z())
            );

            point3 max(
                std::fmax(std::fmax(a.x(), b.x()),c.x()),
                std::fmax(std::fmax(a.y(), b.y()),c.y()),
                std::fmax(std::fmax(a.z(), b.z()),c.z())
            );
            bbox = aabb(min,max);

         }



        

        // void setNormal(hit_record& rec){
        //     forMain = rec;
        // }

        // vec3 getNormal(){
        //     return forMain.normal;
        // }

        bool hit(const ray&r, interval ray_t, hit_record& rec) const override{

            double earyT;

            vec3 triEdge1 = b - a; // A to B
            vec3 triEdge2 = c - a; // A to C
            vec3 triFlatCross = cross(triEdge1, triEdge2); // Cross product which way the plane is facing
            //Cross product and normal vector are the same thing

            vec3 NormalizedFlatPlane = normalize(triFlatCross); //The plane is technically a infinite size and normalizing it just good practice.
            //Normalizing is just direction sooo



            //plane equation
            // scalar = n-> * (a-> - p->)
            // n is planes normal
            // p is some point on the plane
            // a is the test point


            //ray equation
            //p-> = s-> + d-> * t
            // s is ray start point, d is direction, t is distance to travel

            //0 = n*((s+d*t)-p)
            //0 = n*s +n*d*t-n*p

            // t = n(p-s) / (n*d)


            //denominator check makes sure the ray is not going paralel to the plain
            //It would never hit

            float ndot = dot(NormalizedFlatPlane, r.direction());


            if(std::fabs(ndot) < 1e-8){
                return false;
            }

            // //Added another check
            // if(abs(ndot) < 0.0001f || abs(ndot) > ray_t.max){
            //     return false;
            // }


            float n_dot_ps = dot(NormalizedFlatPlane,a - r.origin());
            earyT = n_dot_ps / ndot;

            if(!ray_t.surrounds(earyT)){
                return false;
            }

            vec3 pointPlan = r.origin() + earyT * r.direction(); //The point on the plane the ray hits
            //Now need to check whether it is in the triangle


            //Creating edges
            vec3 AtoB = b - a;
            vec3 BtoC = c - b;
            vec3 CtoA = a - c;

            //Create each point
            vec3 AtoPoint = pointPlan - a;
            vec3 BtoPoint = pointPlan - b;
            vec3 CtoPoint = pointPlan - c;

            //Test vectors to compare to the normal of the triangle
            vec3 ATestVec = cross(AtoB, AtoPoint);
            vec3 BTestVec = cross(BtoC, BtoPoint);
            vec3 CTestVec = cross(CtoA, CtoPoint);

            bool AtestVecMatches = dot(ATestVec, NormalizedFlatPlane) > 0.f;
            bool BtestVecMatches = dot(BTestVec, NormalizedFlatPlane) > 0.f;
            bool CtestVecMatches = dot(CTestVec, NormalizedFlatPlane) > 0.f;

            bool hitTriangle = AtestVecMatches && BtestVecMatches && CtestVecMatches;

            // rec.t = null;
            // rec.p = r.at(double t);
            // rec.normal = ()

            if(hitTriangle == true){
                //Cross(C-B, P-B)
                //Cross(BtoC,BtoPoint);
                //Where BtoC is: vec3 BtoC = c - b;
                //P-B is: vec3 BtoPoint = pointPlan - b;
                double alpha = BTestVec.length() / triFlatCross.length();



                //Cross(A-C, P-C)
                //Cross(CtoA,CtoPoint);
                double beta = CTestVec.length() / triFlatCross.length();
                //Cross(B-A, P-A)
                double gamma = ATestVec.length() / triFlatCross.length();
                //std::cout << triFlatCross.length();

                rec.t = earyT;
                rec.p = pointPlan;
                // vec3 outwardNormal = normalize(NormalizedFlatPlane);
                rec.set_face_normal(r, NormalizedFlatPlane);
                rec.mat = mat;
                //Alpha, Beta, Gamma, uv0, uv1, uv2, u , v
                get_triangle_uv(alpha,beta, gamma, uv0,uv1,uv2, rec.u, rec.v);
                //setNormal(rec);
                if((rec.u > 1) || (rec.v > 1) || (rec.u < 0) || (rec.v < 0)){
                    std::clog << "u: " << rec.u << " v: " << rec.v << "\n";
                }
                
                return true;
                
            }   


            // std::cout << hitTriangle;

            return hitTriangle;

        }

        aabb bounding_box() const override { return bbox; }

    private:
        vec3 a,b,c;
        shared_ptr<material> mat;
        vec3 uv0,uv1,uv2;
        // hit_record& forMain = form;
        aabb bbox;


        //P = uA + vB + wC
        // A = v1, B = v2, C = 
        static void get_triangle_uv(double alpha, double beta, double gamma,
        const vec3 uv0, const vec3 uv1, const vec3 uv2,
         double& u, double& v) {

        //u is width
        //v is height

        // u = phi / (2*pi);
        // v = theta / pi;

        u = alpha*uv0.x() + beta*uv1.x() + gamma*uv2.x();
        v = alpha*uv0.y() + beta*uv1.y() + gamma*uv2.y();
        // return color(rec.u, rec.v, 0.0);
    }
};




    

#endif