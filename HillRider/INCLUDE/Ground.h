#ifndef _HILL_GROUND_H_
#define _HILL_GROUND_H_

#include <SDL2/SDL_render.h>
#include <stdint.h>
#include <stddef.h>
#include <inttypes.h>
#include "Utils.h"

#define PATH_IMG_SIZE 150

#define GROUND_LENGTH ((WIN_WIDTH/PATH_IMG_SIZE)+1)

typedef enum hill_type{
    TRIANGLE,
    RECTANGLE,
    TRAPEZIUM
}HillType;

typedef struct polygon{
    uint32_t *vertices;
    size_t len;
    HillType type;
    SDL_Rect img_rect;
}Polygon;

typedef struct ground{
    Polygon *polygons;
    size_t polygons_length;
} Ground;


void InitGround(SDL_Renderer *ren);
void MoveGround();

void RenderGround(SDL_Renderer *ren);

#endif