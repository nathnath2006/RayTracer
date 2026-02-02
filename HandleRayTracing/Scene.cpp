#include "CameraRay.h"
#include  "Scene.h"
#include "../LinAlg/VectorCalc.h"

RyT::Scene::Scene() {

    //configure camera settings
    m_Camera.SetPosition( Vector<double>{std::vector<double>{0.0, -10.0, 0.0}});
    m_Camera.SetAt( Vector<double>{std::vector<double>{0.0, 0.0, 0.0}});
    m_Camera.SetUp( Vector<double>{std::vector<double>{0.0, 0.0, 1.0}});
    m_Camera.SetHorzSize(0.25);
    m_Camera.SetAspect(16.0/9.0);
    m_Camera.UpdateCameraGeometry();

    //Test Sphere
    m_ObjectList.push_back(std::make_shared<Ray::Sphere>(Ray::Sphere()));

    //Test Light
    m_Lightlist.push_back(std::make_shared<Ray::PointLight>(Ray::PointLight()));
    m_Lightlist.at(0) -> m_light_location = Vector<double>{std::vector<double>{5.0, -10.0, -5.0}};
    m_Lightlist.at(0) -> m_light_color = Vector<double>{std::vector<double>{250.0,128.0,132.0}};
}

bool RyT::Scene::Render(Image &Output) {

    // Dimension of the output image
    int x_size = Output.GetXSize();
    int y_size = Output.GetYSize();

    //Loop over each pixel
    Ray::Ray cameraRay;
    Vector<double> intPoint {3};
    Vector<double> localNormal {3};
    Vector<double> localColor {3};

    double xScalFact = 1.0 / (static_cast<double>(x_size) / 2.0);
    double yScalFact = 1.0 / (static_cast<double>(y_size) / 2.0);
    double minDist = 1e6;
    double maxDist = 0.0;

    //We normalize each coordinate as GenerateRay works with those
    for (int x = 0; x < x_size; ++x) {
        for (int y = 0; y < y_size; ++y) {
            double normX = (static_cast<double>(x) * xScalFact) - 1;
            double normY = (static_cast<double>(y) * yScalFact) - 1;

            //Ray is generated
            m_Camera.GenerateRay(normX, normY, cameraRay);

            //We check for an intersection for objects in the scene

            for (auto object : m_ObjectList) {

                bool validInteresction = object->TestIntersection(cameraRay, intPoint, localNormal, localColor);

                if (validInteresction) {
                    //Intensity at a given point
                    double intensity;
                    Vector<double> color {3};
                    bool Illuminated = false;

                    for (auto light : m_Lightlist) {

                        Illuminated = light -> Illumination(intPoint, localNormal, m_ObjectList, object, color, intensity);
                    }

                    //We calculate the distance between each point and the camera
                    double dist = (intPoint - cameraRay.m_point1).Norm();
                    if (dist > maxDist) {
                        maxDist = dist;
                    }

                    if (dist < minDist) {
                        minDist = dist;
                    }

                    if (Illuminated) {

                        Output.SetPixel(x, y, 121.0 * intensity, 138.0 * intensity, 102.0 * intensity);
                    }

                    else {
                        Output.SetPixel(x, y, 0.0, 0.0, 0.0);
                    }
                }
                else {
                    Output.SetPixel(x, y, 0.0, 0.0, 0.0);
                }

            }

        }
    }

    std::cout << "minDist: " << minDist << std::endl;
    std::cout << "maxDist: " << maxDist << std::endl;

    return true;
}
