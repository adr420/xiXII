
#pragma once

#include <SDL2/SDL.h>

#ifdef __cplusplus
extern "C" {

typedef struct {
	int x;
	int y;
	int radius;
} Circle;

void RenderCircle(SDL_Renderer *ren,Circle *b)
{
	int cx = (int)b->x;
	int cy = (int)b->y;

	int sx = cx - b->radius;
	int sy = cy - b->radius;

	int ex = cx + b->radius;
	int ey = cy + b->radius;

	for (int i = sx; i <= ex; i++)
	{
		for (int j = sy; j <= ey; j++)
		{

			if (((cx-i))*(cx-i) + ((cy-j)*(cy-j)) <= b->radius*b->radius)
			{
				SDL_RenderDrawPoint(ren,i,j);
			}
		}
	}
}


}
#endif // __cplusplus
