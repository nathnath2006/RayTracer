#include "CameraRay.h"

//Constructors
Ray::Ray::Ray() {
    m_point1 = Vector<double>{std::vector<double>{0.0, 0.0, 0.0}};
    m_point2 = Vector<double>{std::vector<double>{0.0, 0.0, 1.0}};
    m_p1Top2 = m_point2 - m_point1;


}

Ray::Ray::Ray(const Vector<double> &p1, const Vector<double> &p2) {
    m_point1 = p1;
    m_point2 = p2;
    m_p1Top2 = m_point2 - m_point1;
}

//Ray functions
Vector<double> Ray::Ray::GetPoint1() const {
    return m_point1;
}

Vector<double> Ray::Ray::GetPoint2() const {
    return m_point2;
}

