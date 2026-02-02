#include "Camera.h"
#include "../HandleRayTracing/CameraRay.h"

Ray::Camera::Camera() {

    //Default Constructor
    m_CameraPosition = Vector<double> {std::vector<double> {0.0, 0.0 ,0.0}};
    m_CameraAt = Vector<double> {std::vector<double> {0.0, 0.0, 0.0}};
    m_CameraUpVector = Vector<double> {std::vector<double> {0.0, 0.0, 0.0}};
    m_CameraProjectionLength = 1.0;
    m_CameraAspect = 1.0;
    m_CameraHsize = 1.0;

}


// Set and Get functions

void Ray::Camera::SetPosition(const Vector<double> &newPosition) {
    m_CameraPosition = newPosition;
}

void Ray::Camera::SetAt(const Vector<double> &newAt) {
    m_CameraAt = newAt;
}

void Ray::Camera::SetUp(const Vector<double> &upVector) {
    m_CameraUpVector = upVector;
}

void Ray::Camera::SetProjectionLength(double projectionLength) {
    m_CameraProjectionLength = projectionLength;
}

void Ray::Camera::SetAspect(double Aspect) {
    m_CameraAspect = Aspect;
}

void Ray::Camera::SetHorzSize(double Hsize) {
    m_CameraHsize = Hsize;
}

Vector<double> Ray::Camera::GetPosition() {
    return m_CameraPosition;
}

Vector<double> Ray::Camera::GetAt() {
    return m_CameraAt;
}

double Ray::Camera::GetProjectionLength() {
    return m_CameraProjectionLength;
}

double Ray::Camera::GetHorzSize() {
    return m_CameraHsize;
}

double Ray::Camera::GetAspect() {
    return m_CameraAspect;
}

Vector<double> Ray::Camera::GetUpVector() {
    return m_CameraUpVector;
}

Vector<double> Ray::Camera::GetUvector() {
    return m_Uvector;
}

Vector<double> Ray::Camera::GetVvector() {
    return m_Vvector;
}

Vector<double> Ray::Camera::GetScreenCenter() {
    return m_ScreenCenter;
}

// Update function

void Ray::Camera::UpdateCameraGeometry() {

    m_AlignmentVector = m_CameraAt - m_CameraPosition;
    m_AlignmentVector.Normalize();

    m_Uvector = Vector<double>::cross(m_AlignmentVector, m_CameraUpVector);
    m_Uvector.Normalize();
    m_Vvector = Vector<double>::cross(m_Uvector, m_AlignmentVector);

    // The idea is from the camera go forward upto the screen, using the alignment vector (tells us where the camera looks)
    m_ScreenCenter = m_CameraPosition + (m_AlignmentVector * m_CameraProjectionLength);

    //We adapt the U & and V vectors to match the new screen size and aspect ratio
    m_Uvector = m_Uvector * m_CameraHsize;
    m_Vvector = m_Vvector * (m_CameraHsize / m_CameraAspect);

}

bool Ray::Camera::GenerateRay(float pScreenX, float pScreenY, Ray &CameraRay) {
    // Values are assumed between -1 and 1
    // Compute screen point location in world coordinates

    Vector<double> ScreenWorld = m_ScreenCenter + (m_Uvector * pScreenX);
    Vector<double> ScreenWorldCoord = ScreenWorld + (m_Vvector * pScreenY);

    CameraRay.m_point1 = m_CameraPosition;
    CameraRay.m_point2 = ScreenWorldCoord;
    CameraRay.m_p1Top2 = CameraRay.m_point2 - CameraRay.m_point1;

    return true;
}

