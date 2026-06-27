#ifndef _PLATFORMER_ENTITY_
#define _PLATFORMER_ENTITY_

#include <SDL2/SDL.h>
#include "../map/Map.hpp"

namespace platformer_engine
{

class Entity
{
    protected:
    
    SDL_Rect entity_rect;
    SDL_Texture* entity_texture;

    public:

    Entity(SDL_Rect rect, SDL_Texture *tex);
    void collides(* map);
    virtual void render(SDL_Renderer *ren)=0;
};


} // namespace platformer_entity

#endif