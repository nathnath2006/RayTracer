#ifndef RAYTRACER_OBJECT_H
#define RAYTRACER_OBJECT_H

#include "../LinAlg/VectorCalc.h"
#include "../HandleRayTracing/CameraRay.h"

namespace Ray {

    class Object {

    public:
        // constructor and destructor
        Object();
        virtual ~Object();

        virtual bool TestIntersection(const Ray &castRay, Vector<double> &intPoint, Vector<double> &localNormal, Vector<double> &localColor);
        bool ApproxFloat(const double f1, const double f2);

    public:
        Vector<double> m_baseColor {3};
    };
}

#endif //RAYTRACER_OBJECT_H