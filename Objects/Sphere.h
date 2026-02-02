#ifndef RAYTRACER_SPHERE_H
#define RAYTRACER_SPHERE_H

#include "Object.h"

namespace Ray{

    class Sphere : public Object {

    public:
        // Default constructor, makes a sphere at the origin
        Sphere();

        virtual ~Sphere() override;

        virtual bool TestIntersection(const Ray &castRay, Vector<double> &intPoint, Vector<double> &localNormal, Vector<double> &localColor) override;

    private:
    };

}

#endif //RAYTRACER_SPHERE_H