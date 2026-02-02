#ifndef RAYTRACER_CAMERA_H
#define RAYTRACER_CAMERA_H

#include "../LinAlg/VectorCalc.h"
#include "../HandleRayTracing/CameraRay.h"

namespace Ray {

    class Camera {
    public:
        //Constructor
        Camera();

        //Handles camera state in space
        void SetPosition(const Vector<double> &newPosition);
        void SetAt(const Vector<double> &newAt);
        void SetUp(const Vector<double> &upVector);
        void SetProjectionLength(double projectionLength);
        void SetAspectRatio(double AspectRatio);
        void SetHorzSize(double Hsize);
        void SetAspect(double Aspect);

        //Handles returning camera parameters
        Vector<double> GetPosition();
        Vector<double> GetAt();
        Vector<double> GetUpVector();
        Vector<double> GetUvector();
        Vector<double> GetVvector();
        Vector<double> GetScreenCenter();
        double GetProjectionLength();
        double GetHorzSize();
        double GetAspect();

        //Ray generation
        bool GenerateRay(float pScreenX, float pScreenY, Ray &CameraRay);

        //Handles updating camera state
        void UpdateCameraGeometry();

    private:
        Vector<double> m_CameraPosition {3};
        Vector<double> m_CameraAt {3};
        Vector<double> m_CameraUpVector {3};
        double m_CameraProjectionLength;
        double m_CameraHsize;
        double m_CameraAspect;

        Vector<double> m_AlignmentVector {3};
        Vector<double> m_Uvector {3};
        Vector<double> m_Vvector {3};
        Vector<double> m_ScreenCenter {3};


    };
}


#endif //RAYTRACER_CAMERA_H