#ifndef RAYTRACER_POINTLIGHT_H
#define RAYTRACER_POINTLIGHT_H

#include "../HandleRayTracing/light.h"

namespace Ray {;

    class PointLight : public light {

    public:
        //constructor and destructor
        PointLight();
        virtual ~PointLight() override;

        //Illumination function
        virtual bool Illumination(const Vector<double> &intPoint, const Vector<double> &localNormal, const std::vector<std::shared_ptr<Object>> &ObjectList,
            const std::shared_ptr<Object> &currentObject, Vector<double> &color, double &intensity) override;
    };
}



#endif //RAYTRACER_POINTLIGHT_H