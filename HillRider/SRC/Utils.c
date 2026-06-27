#include "Utils.h"
#include <assert.h>
#include <SDL2/SDL_render.h>
#include <SDL2/SDL_image.h>

SDL_Texture* LoadImage(SDL_Renderer* ren,const char *path)
{
    SDL_Surface *img = IMG_Load(path);

    if (img == NULL)
    {
        assert("Error in Loading Image:");
        return NULL;
    }

    SDL_Texture *tx = SDL_CreateTextureFromSurface(ren,img);

    if (tx == NULL)
    {
        assert("Error in Loading texture");
    }

    return tx;
}

