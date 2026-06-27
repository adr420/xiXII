#ifndef __HRIDER_UTIL__
#define __HRIDER_UTIL__


#include <SDL2/SDL_render.h>

#define WIN_WIDTH 480
#define WIN_HEIGHT 640

#define HILL_PATH_IMG "./img/hill_path.png"
#define HILL_PATH_VERTICES (uint32_t[]){};
#define HILL_PATH_VERTICES_LENGTH

#define PLAIN_PATH_IMG "./img/plain_path.png"
#define HILL_PATH_VERTICES (uint32_t[]){};
#define HILL_PATH_VERTICES_LENGTH


#define PLATEAU_PATH_IMG "./img/plateau_path.png"
#define HILL_PATH_VERTICES (uint32_t[]){};
#define HILL_PATH_VERTICES_LENGTH


SDL_Texture* LoadImage(SDL_Renderer *ren,const char *path);



#endif