#ifndef RAYTRACER_HANDLESCENE_H
#define RAYTRACER_HANDLESCENE_H

#include <vector>
#include <SDL.h>
#include <memory>
#include  "HandleImage.h"
#include "../Objects/pointlight.h"
#include "../Camera/Camera.h"
#include "../Objects/Sphere.h"

namespace RyT {
    class Scene {
    public:

        Scene();

        //Rendering function
        bool Render(Image &Output);

    //Functions
    private:

    //members
    private:
        Ray::Camera m_Camera;

        //Will handle objects in scene
        std::vector<std::shared_ptr<Ray::Object>> m_ObjectList;

        //Will handles lights in the scene
        std::vector<std::shared_ptr<Ray::light>> m_Lightlist;

    };
}

#endif //RAYTRACER_HANDLESCENE_H