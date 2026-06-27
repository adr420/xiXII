#include "Ground.h"
#include "Utils.h"
#include <stdlib.h>

SDL_Texture *hill_path = NULL;
SDL_Texture *plateau_path = NULL;
SDL_Texture *plain_path = NULL;

Ground game_ground;

void InitGround(SDL_Renderer *ren)
{
    hill_path = LoadImage(ren,HILL_PATH_IMG);
    plain_path = LoadImage(ren,PLAIN_PATH_IMG);
    plateau_path = LoadImage(ren,PLATEAU_PATH_IMG);

    SDL_Texture* gPathArr[3];

    gPathArr[TRAPEZIUM] = plateau_path;
    gPathArr[TRIANGLE] = hill_path;
    gPathArr[RECTANGLE] = plain_path;

    for (int i = 0; i < GROUND_LENGTH; i++)
    {
        
    }

}

void RenderGround(SDL_Renderer *ren)
{
    for (int i = 0; i < GROUND_LENGTH; i++)
    {
        SDL_RenderCopy(ren,game_ground.map[i],NULL,&game_ground.polygons[i].img_rect);
    }
}
