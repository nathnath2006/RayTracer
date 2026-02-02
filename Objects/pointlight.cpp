#include "pointlight.h"

//Constructor and Destructor
Ray::PointLight::PointLight() {

    m_light_color = Vector<double>{std::vector<double> {255.0, 255.0, 255.0}};
    m_light_intensity = 1.0;
}


Ray::PointLight::~PointLight() {

}

//Illumination function
bool Ray::PointLight::Illumination(const Vector<double> &intPoint, const Vector<double> &localNormal, const std::vector<std::shared_ptr<Object> > &ObjectList, const std::shared_ptr<Object> &currentObject, Vector<double> &color, double &intensity) {


    //Light direction vector
    Vector<double>light_direction = (m_light_location - intPoint).NormalizedVector();

    //We compute the angle between the normal of the surface and the light ray to the intersection point
    double angle = acos(Vector<double>::dot(localNormal, light_direction));

    // if the angle is > 90, the surface recieves no light (rip bozo)
    if (angle > M_PI_2) {

        color = m_light_color;
        intensity = 0.0;
        return false;
    }

    else {

        color = m_light_color;
        intensity = m_light_intensity * (1.0 - angle /  M_PI_2);
        return true;

    }

    return true;
}
