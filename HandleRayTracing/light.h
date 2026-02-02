#ifndef RAYTRACER_LIGHT_H
#define RAYTRACER_LIGHT_H

#include <memory>
#include "CameraRay.h"
#include "../LinAlg/VectorCalc.h"
#include "../Objects/Object.h"

namespace Ray {

    class light {

    public:
        //Constructor and destructor
        light();
        virtual ~light();

        //Compute the illumination of a surface by a lightsource
        virtual bool Illumination(const Vector<double> &intPoint, const Vector<double> &localNormal,
            const std::vector<std::shared_ptr<Object>> &ObjectList, const std::shared_ptr<Object> &currentObject,
            Vector<double> &color, double &intensity);

    public:
        Vector<double> m_light_color {3};
        Vector<double> m_light_location {3};
        double m_light_intensity;
    };
}

#endif //RAYTRACER_LIGHT_H