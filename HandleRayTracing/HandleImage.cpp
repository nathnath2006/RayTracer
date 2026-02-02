#include "HandleImage.h"

Image::Image() {
    m_x_size = 0;
    m_y_size = 0;
    m_pTexture = nullptr;
}

Image::~Image() {
    if (m_pTexture != nullptr) {
        SDL_DestroyTexture((m_pTexture));
    }
}

void Image::Initialize(const int x_size, const int y_size, SDL_Renderer *pRenderer) {

    //resize image arrays
    m_rChannel.resize(x_size, std::vector<double>(y_size, 0.0));
    m_gChannel.resize(x_size, std::vector<double>(y_size, 0.0));
    m_bChannel.resize(x_size, std::vector<double>(y_size, 0.0));

    //Store the dimensions
    m_x_size = x_size;
    m_y_size = y_size;

    //Store the pointer
    m_pRenderer = pRenderer;

    //Initalize texture
    InitTexture();

}

void Image::SetPixel(const int x, const int y, const double red, const double green, const double blue) {
    m_rChannel.at(x).at(y) = red;
    m_gChannel.at(x).at(y) = green;
    m_bChannel.at(x).at(y) = blue;

}

void Image::Display() {

    //Allocate memory for a pixel buffer
    //Useful for the preview function
    Uint32 *tempPixel = new Uint32[m_x_size * m_y_size];

    //Clear the buffer
    memset(tempPixel, 0, m_x_size * m_y_size * sizeof(Uint32));

    for (int x = 0; x<m_x_size; ++x) {
        for (int y = 0; y <m_y_size; ++y) {
            tempPixel[(y*m_x_size)+x] = ConvertColor(m_rChannel.at(x).at(y),m_gChannel.at(x).at(y), m_bChannel.at(x).at(y));
        }
    }

    //Update the texture with the new pixels
    SDL_UpdateTexture(m_pTexture, nullptr, tempPixel, m_x_size*sizeof(Uint32));
    delete[] tempPixel;

    //Feed the textures to the renderer
    SDL_Rect sdlRect, bounds;
    sdlRect.x = 0;
    sdlRect.y = 0;
    sdlRect.w = m_x_size;
    sdlRect.h = m_y_size;
    bounds = sdlRect;
    SDL_RenderCopy(m_pRenderer, m_pTexture, &sdlRect, &bounds);
}

void Image::InitTexture() {

    Uint32 rmask, gmask, bmask, amask;

    //Ensure no color mess-up while reading the bytes
#if SDL_BYTEORDER == SDL_BIG_ENDIAN
    rmask = 0xff000000;
    gmask = 0x00ff0000;
    bmask = 0x0000ff00;
    amask = 0x000000ff;
#else
    rmask = 0x000000ff;
    gmask = 0x0000ff00;
    bmask = 0x00ff0000;
    amask = 0xff000000;
#endif

    //check that the texture pointer is empty
    if (m_pTexture != nullptr) {
        SDL_DestroyTexture(m_pTexture);
    }

    //Create the texture storing the image
    SDL_Surface *tempSurface = SDL_CreateRGBSurface(0, m_x_size, m_y_size, 32, rmask, gmask, bmask, amask);
    m_pTexture = SDL_CreateTextureFromSurface(m_pRenderer, tempSurface);
    SDL_FreeSurface(tempSurface);
}

Uint32 Image::ConvertColor(const double red, const double green, const double blue) {

    unsigned char r = static_cast<unsigned char>(red);
    unsigned char g = static_cast<unsigned char>(green);
    unsigned char b = static_cast<unsigned char>(blue);

#if SDL_BYTEORDER == SDL_BIG_ENDIAN
    Uint32 PixelColor = (r << 24) | (g << 16) | (b << 8) | 255;
#else
    Uint32  PixelColor = (255 << 24) | (b << 16) |  (g << 8) | r;
#endif

    return PixelColor;
}

int Image::GetXSize() {

    return m_x_size;
}

int Image::GetYSize() {

    return m_y_size;
}
