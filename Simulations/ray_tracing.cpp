#include <iostream>
#include <cmath>
#include <SDL2/SDL.h>
#include "Circle.h"

using namespace std;

#define WINDOW_WIDTH 1200
#define WINDOW_HEIGHT 600
#define RAY_LENGTH (WINDOW_HEIGHT > WINDOW_WIDTH ? WINDOW_HEIGHT : WINDOW_WIDTH)
#define RAYS_NUMBER 300

typedef struct ray
{
	double x_start,y_start;
	double angle;
	double x_end,y_end;
}Ray;

void generate_rays(Circle circle, Ray ray_arr[RAYS_NUMBER])
{
	for (int i = 0; i < RAYS_NUMBER; i++)
	{
		double angle = ((double)i / RAYS_NUMBER) * 2 * M_PI;
		Ray ray = {circle.x,circle.y,angle};
		ray_arr[i] = ray;
	}
}

void RenderRays(SDL_Renderer *ren, Ray rays[RAYS_NUMBER], Circle object)
{
	double radius_sqr = pow(object.radius,2);

	for (int i = 0; i < RAYS_NUMBER; i++)
	{
		Ray ray = rays[i];

		int end_of_screen = 0;
		int object_hit = 0;

		double step = 1;
		double x_draw = ray.x_start;
		double y_draw = ray.y_start;

		while(!end_of_screen && !object_hit)
		{
			x_draw += step*cos(ray.angle);
			y_draw += step*sin(ray.angle);

			SDL_Rect pixel = (SDL_Rect){x_draw,y_draw,2,2};
			SDL_RenderFillRect(ren,&pixel);


			if (x_draw < 0 || x_draw > WINDOW_WIDTH)
			{
				end_of_screen = 1;
			}
			else if (y_draw < 0 || y_draw > WINDOW_HEIGHT)
			{
				end_of_screen = 1;
			}

			double dist_sqr = pow(x_draw - object.x,2) + pow(y_draw - object.y,2);

			if(dist_sqr < radius_sqr)
			{
				object_hit = true;
			}
		}

	}
}


int main(int ac,char *av[])
{
	if (SDL_Init(SDL_INIT_EVERYTHING) != 0)
	{
		cout << SDL_GetError() << endl;
		return (EXIT_FAILURE);
	}

	SDL_Window *win = SDL_CreateWindow("ray_tracer",SDL_WINDOWPOS_CENTERED,SDL_WINDOWPOS_CENTERED,WINDOW_WIDTH,WINDOW_HEIGHT,SDL_WINDOW_SHOWN);
	SDL_Renderer *ren = SDL_CreateRenderer(win, -1, SDL_RENDERER_ACCELERATED);

	SDL_Event e;
	bool running = true;

	Circle source_circle = {100,100,60};
	Circle shadow_circle = {800,300,100};

	Ray ray_arr[RAYS_NUMBER];
	generate_rays(source_circle, ray_arr);


	while(running)
	{
		while(SDL_PollEvent(&e))
		{
			if (e.type == SDL_QUIT)
				running = false;
			else if (e.type == SDL_KEYDOWN && e.key.keysym.sym == SDLK_ESCAPE)
				running = false;
			else if (e.type == SDL_MOUSEMOTION && e.motion.state != 0)
			{
				source_circle.x = e.motion.x;
				source_circle.y = e.motion.y;
				generate_rays(source_circle, ray_arr);
			}
		}
		SDL_SetRenderDrawColor(ren,0,0,0,255);
		SDL_RenderClear(ren);

		SDL_SetRenderDrawColor(ren,220,220,50,255);
		RenderRays(ren,ray_arr,shadow_circle);

		SDL_SetRenderDrawColor(ren,255,255,255,255);
		RenderCircle(ren,&source_circle);

		SDL_SetRenderDrawColor(ren,130,130,130,255);
		RenderCircle(ren,&shadow_circle);

		SDL_RenderPresent(ren);
		SDL_Delay(16);
	}


	SDL_Quit();
	return (EXIT_SUCCESS);
}
