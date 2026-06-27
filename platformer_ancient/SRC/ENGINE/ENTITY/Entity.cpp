#include "Entity.hpp"

namespace platformer_engine
{

Entity::Entity(SDL_Rect rect,SDL_Texture *tex)
{
    this->entity_rect = rect;
    this->entity_texture = tex;
}


} // namespace platformer_engine