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
	bool visible;
	double x_end,y_end;
}Ray;

void handle_ray_collision_with_circle(const Circle source_circle, Ray ray_arr[RAYS_NUMBER], const Circle obs_circle)
{
	double source_obs_dist = sqrt(pow(obs_circle.x - source_circle.x,2) + pow(obs_circle.y - source_circle.y,2));

	double angle1 = acos((obs_circle.x - source_circle.x)/source_obs_dist);
	double hit_ray_angle_anticlockwise = angle1 + asin(obs_circle.radius/source_obs_dist);

	double hit_ray_angle_clockwise = 2*M_PI-(hit_ray_angle_anticlockwise);

	for (int i = 0; i < RAYS_NUMBER; i++)
	{
		if (ray_arr[i].angle < hit_ray_angle_anticlockwise ||
			ray_arr[i].angle > hit_ray_angle_clockwise)
		{
			ray_arr[i].visible = false;
		}
	}
}

void generate_rays(Circle circle, Ray ray_arr[RAYS_NUMBER])
{
	for (int i = 0; i < RAYS_NUMBER; i++)
	{
		double angle = ((double)i / RAYS_NUMBER) * 2 * M_PI;
		Ray ray = {circle.x,circle.y,angle,true};
		ray.x_end = ray.x_start + cos(angle)*(RAY_LENGTH);
		ray.y_end = ray.y_start + sin(angle)*(RAY_LENGTH);
		ray_arr[i] = ray;
	}
}

void RenderRays(SDL_Renderer *ren, Ray rays[RAYS_NUMBER])
{
	for (int i = 0; i < RAYS_NUMBER; i++)
	{
		if (rays[i].visible)
		SDL_RenderDrawLine(ren,rays[i].x_start,rays[i].y_start,rays[i].x_end,rays[i].y_end);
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
	SDL_Renderer *ren = SDL_CreateRenderer(win, -1, 0);

	SDL_Event e;
	bool running = true;

	Circle source_circle = {100,100,80};
	Circle shadow_circle = {700,300,140};

	Ray ray_arr[RAYS_NUMBER];
	generate_rays(source_circle, ray_arr);
	handle_ray_collision_with_circle(source_circle, ray_arr, shadow_circle);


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
				handle_ray_collision_with_circle(source_circle, ray_arr, shadow_circle);
			}
		}
		SDL_SetRenderDrawColor(ren,45,45,45,255);
		SDL_RenderClear(ren);

		SDL_SetRenderDrawColor(ren,255,255,255,255);
		RenderCircle(ren,&source_circle);

		SDL_SetRenderDrawColor(ren,200,200,200,255);
		RenderRays(ren,ray_arr);

		SDL_SetRenderDrawColor(ren,255,255,255,255);
		RenderCircle(ren,&shadow_circle);

		SDL_RenderPresent(ren);
		SDL_Delay(16);
	}


	SDL_Quit();
	return (EXIT_SUCCESS);
}
