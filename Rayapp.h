#ifndef RAYTRACER_RAYAPP_H
#define RAYTRACER_RAYAPP_H

#include<SDL.h>
#include "HandleRayTracing/HandleImage.h"
#include "HandleRayTracing/Scene.h"
#include "LinAlg/VectorCalc.h"

class Rayapp {

public:
    Rayapp();
    int Execute();
    bool Init();
    void GetEvent(SDL_Event * event);
    void OnLoop();
    void Render();
    void Exit();

private:
    void PrintVector(const Vector<double> &inPutVector);

private:
    //Image Instance
    Image m_image;

    //Scene Instance
    RyT::Scene m_scene;

    //SDL2 Variables
    bool IsRunning;
    SDL_Window * pWindow;
    SDL_Renderer * pRenderer;

};

#endif