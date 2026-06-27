#include "UI.hpp"
#include <SDL2/SDL.h>
#include <iostream>
#include <SDL2/SDL_image.h>
#include <SDL2/SDL_ttf.h>

using namespace std;

namespace platformer_engine
{

UIComponent::UIComponent(SDL_Rect bounds)
{
    this->bounds = bounds;
}


// ImageView ----
//              |

ImageView::ImageView(SDL_Rect bounds,const char *src,SDL_Renderer *ren):UIComponent(bounds)
{
    this->bounds = bounds;
    this->srcRect = NULL;
    this->imgTexture = NULL;
    this->loadImage(ren,src);
}

void ImageView::loadImage(SDL_Renderer* ren,const char *src)
{
    if (this->imgTexture != NULL) SDL_DestroyTexture(this->imgTexture);

    SDL_Surface* imgSf = IMG_Load(src);
    SDL_Texture* imgTx = SDL_CreateTextureFromSurface(ren,imgSf);

    this->imgTexture = imgTx;
}

void ImageView::render(SDL_Renderer *ren)
{
    SDL_RenderCopy(ren,this->imgTexture,this->srcRect,&this->bounds);
}

ImageView::~ImageView()
{
    SDL_DestroyTexture(this->imgTexture);
}

// TextView ----
//              |

TextView::TextView(SDL_Rect bounds,const char *text,SDL_Renderer *ren):UIComponent(bounds)
{
    this->bounds = bounds;
    this->txtTexture = NULL;
    this->loadText(ren,text);
}

void TextView::loadText(SDL_Renderer* ren,const char *text,int size,SDL_Color color)
{
    TTF_Font *font = TTF_OpenFont("./font/font.ttf",size);

    if (font == NULL)
    {
        cout << "font error:" << TTF_GetError() << endl;
        exit(EXIT_FAILURE);
    }

    SDL_Surface *txSf = TTF_RenderText_Solid(font,text,color);
    this->txtTexture = SDL_CreateTextureFromSurface(ren,txSf);
}

void TextView::render(SDL_Renderer *ren){
    SDL_RenderCopy(ren,this->txtTexture,NULL,&this->bounds);
}

TextView::~TextView(){
    SDL_DestroyTexture(this->txtTexture);
}

// ButtonView ----
//                |


} // namespace platformer