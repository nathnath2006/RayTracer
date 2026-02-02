#ifndef RAYTRACER_IMAGE_H
#define RAYTRACER_IMAGE_H

#include <string>
#include <vector>
#include <SDL.h>

class Image {

public:
    //Constructor
    Image();

    //Destructor;
    ~Image();

    //Functions to render an image
    void Initialize (const int x_size, const int y_size, SDL_Renderer * pRenderer);
    void SetPixel (const int x, const int y, const double red, const double green, const double blue);
    void Display ();

    //Functions for image dimesion (Scene Helper)
    int GetXSize();
    int GetYSize();

private:
    Uint32 ConvertColor(const double red, const double green, const double blue);
    void InitTexture();

private:
    //array to store color data for the immage
    std::vector<std::vector<double>> m_rChannel;
    std::vector<std::vector<double>> m_gChannel;
    std::vector<std::vector<double>> m_bChannel;

    //Image dimension
    int m_x_size, m_y_size;

    SDL_Renderer *m_pRenderer;
    SDL_Texture *m_pTexture;



};

#endif