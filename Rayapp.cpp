#include "Rayapp.h"
#include "Camera/Camera.h"
#include "HandleRayTracing/Scene.h"
#include "LinAlg/VectorCalc.h"


Rayapp::Rayapp() {
    IsRunning = true;
    pWindow = nullptr;
    pRenderer = nullptr;

}


bool Rayapp::Init() {

    if (SDL_Init(SDL_INIT_EVERYTHING) < 0) {
        return false;
    }

    pWindow = SDL_CreateWindow("RayTracer", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, 1280, 720, SDL_WINDOW_SHOWN);

    if (pWindow != nullptr) {
        pRenderer = SDL_CreateRenderer(pWindow, -1,0);

        //Initialize an instance of the image
        m_image.Initialize(1280, 720, pRenderer);

        //Set the background
        SDL_SetRenderDrawColor(pRenderer, 255, 255, 255, 255);
        SDL_RenderClear(pRenderer);

        //Render the Scene (white)
        m_scene.Render(m_image);

        m_image.Display();
        SDL_RenderPresent(pRenderer);
    }
    else {
        return false;
        }
    return true;

}

int Rayapp::Execute() {
    SDL_Event event;

    if (Init() == false) {
        return -1;
    }

    while (IsRunning) {
        while (SDL_PollEvent(&event) != 0) {
            GetEvent(&event);
        }

        OnLoop();
        Render();
    }
}

void Rayapp::GetEvent(SDL_Event *event) {
    if (event -> type == SDL_QUIT) {
        IsRunning = false;
    }

    if (event->type == SDL_KEYDOWN && event->key.keysym.scancode == SDL_SCANCODE_ESCAPE) {
        IsRunning = false;
    }
}

void Rayapp::OnLoop() {

}

void Rayapp::Render() {
    //Set Background Colors
    //SDL_SetRenderDrawColor(pRenderer, 255,255,255,255);
    //SDL_RenderClear(pRenderer);

    //Render Scene
    //m_scene.Render(m_image);

    //Display Image
    //m_image.Display();

    //Show results
    //SDL_RenderPresent(pRenderer);
}

void Rayapp::Exit() {
    SDL_DestroyRenderer(pRenderer);
    SDL_DestroyWindow(pWindow);
    pWindow = nullptr;
    SDL_Quit();
}

void Rayapp::PrintVector(const Vector<double> &inPutVector) {

    int nRows = inPutVector.GetNumDims();
    for (int row = 0; row < nRows; ++row) {
        std::cout << std::fixed << std::setprecision(3) << inPutVector.GetValue(row) << std::endl ;
    }
}

