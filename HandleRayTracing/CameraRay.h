#ifndef RAYTRACER_RAY_H
#define RAYTRACER_RAY_H

#include "../LinAlg/VectorCalc.h"

namespace Ray {

    class Ray {
    public:

        //constructors
        Ray();
        Ray(const Vector<double> &p1, const Vector<double> &p2);

        Vector<double> GetPoint1() const;
        Vector<double> GetPoint2() const;

    public:
        Vector<double> m_point1 {3};
        Vector<double> m_point2 {3};
        Vector<double> m_p1Top2 {3};

    };
}


#endif //RAYTRACER_RAY_H