#include <math.h>
#include "Object.h"
#include <float.h>

#define EPSILON 1e-21f;
//Constructor and destructor

Ray::Object::Object() {

}

Ray::Object::~Object() {

}

//Oject functions
bool Ray::Object::TestIntersection(const Ray &castRay, Vector<double> &intPoint, Vector<double> &localNormal, Vector<double> &localColor) {
    return false;
}

bool Ray::Object::ApproxFloat(const double f1, const double f2) {
    return fabs(f1-f2) < EPSILON;
}
