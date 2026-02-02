#include "Sphere.h"
#include <math.h>


//Constructor and Destructor
Ray::Sphere::Sphere() {

}

Ray::Sphere::~Sphere() {

}

//Sphere functions
bool Ray::Sphere::TestIntersection(const Ray &castRay, Vector<double> &intPoint, Vector<double> &localNormal, Vector<double> &localColor) {
    //Cf online but basically it's the equivalent of solving a quadratic type equation
    //We start by finding a,b and c
    Vector<double> vhat = castRay.m_p1Top2;
    vhat.Normalize();

    // a = 1.0 as a is equal to the square magnitude of the direction of the cast ray, but as the direction is always an unit vector then a is always 1.
    /* Recall a ray is : R(t) = O + t·D
        This as a sphere is |Point - Center|^2 = r^2
        Then |(O+t.D) - C|^2 = r^2, as all points can be seen as vector from the center
    */
    //Calculate b and C
    double b = 2.0 * Vector<double>::dot(castRay.m_point1, vhat);
    double c = Vector<double>::dot(castRay.m_point1, castRay.m_point1) - 1.0;

    //calculate the discriminant
    double intTest = (b * b) - 4.0 *  c;

    // intTest > 0 means the ray passes the object : its seen.
    //Basic quadratic solving
    if (intTest > 0.0) {

        double n = sqrtf(intTest);
        double t1 = (-b + n) / 2.0;
        double t2 = (-b - n) / 2.0;

        //if one of both is less than 0 then it means that a part of the object is behind.
        //Remember we solve a X^2 type curve, if only one appears it means we clip.
        if ((t1 < 0.0) || (t2 < 0.0)) {
            return false;
        }

        else {
            if (t1 < t2) {
                intPoint = castRay.m_point1 + (vhat * t1);
            }
            else {
                intPoint = castRay.m_point1 + (vhat * t2);
            }

            //compute the local normal
            localNormal = intPoint.NormalizedVector();
        }

        return true;
    }
    else {
        return false;
    }
}
