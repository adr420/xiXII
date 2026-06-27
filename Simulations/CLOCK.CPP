#include <iostream>
#include <SDL2/SDL.h>
#include <SDL2/SDL_syswm.h>
#include <windows.h>
#include <math.h>
#include <time.h>
#include "Circle.h"

using namespace std;

#define WINDOW_X SDL_WINDOWPOS_CENTERED
#define WINDOW_Y SDL_WINDOWPOS_CENTERED
#define WINDOW_WIDTH 480
#define WINDOW_HEIGHT 640

static HWND window_handle(SDL_Window *win)
{
	SDL_SysWMinfo wmInfo;
	SDL_VERSION(&wmInfo.version);
	SDL_GetWindowWMInfo(win,&wmInfo);

	return wmInfo.info.win.window;
}

static const COLORREF transparent_colorref = RGB(0, 0, 0);

int enable_transparency(SDL_Window *window) {
	HWND handle = window_handle(window);
	if(!SetWindowLong(handle, GWL_EXSTYLE, GetWindowLong(handle, GWL_EXSTYLE) | WS_EX_LAYERED)) {
		fprintf(stderr, "SetWindowLong Error\n");
		return 0;
	}
	if(!SetLayeredWindowAttributes(handle, transparent_colorref, 0, 1)) {
		fprintf(stderr, "SetLayeredWindowAttributes Error\n");
		return 0;
	}
	return 1;
}

#define DEG(x) (x*((22.0/7.0)/180.0))
class Clock
{
private:
	Circle clock_circle;

	void render_face(SDL_Renderer *ren)
	{
		SDL_SetRenderDrawColor(ren,24,24,24,255);
		RenderCircle(ren,&clock_circle);

		int x1 = clock_circle.x;
		int y1 = clock_circle.y;
		int x2 = 0;
		int y2 = 0;

		double angle = DEG(0);

		for (int i = 0; i < 12; i++)
		{
			angle = DEG(i*30);
			x2 = x1 + floor(clock_circle.radius * cos(angle));
			y2 = y1 + floor(clock_circle.radius * sin(angle));

			SDL_SetRenderDrawColor(ren,255,230,190,255);

			SDL_RenderDrawLine(ren,x1,y1,x2,y2);
		}
		Circle in_cir = clock_circle;
		in_cir.radius -= 20;

		SDL_SetRenderDrawColor(ren,24,24,24,255);
		RenderCircle(ren,&in_cir);
	}

	void render_hands(SDL_Renderer *ren)
	{
		Circle in_cir = clock_circle;
		in_cir.radius = 10;

		// time setting here
		time_t rawtime;
		struct tm *timeinfo;
		time(&rawtime);
		timeinfo = localtime(&rawtime);



		double hour_angle = DEG((30 * (timeinfo->tm_hour%12) + (6 * timeinfo->tm_min/60.0) - 90));
		double minute_angle = DEG(((6 * timeinfo->tm_min) + (6 * timeinfo->tm_sec/60.0) - 90));
		double second_angle = DEG(((6 * timeinfo->tm_sec) - 90));

		int x1 = in_cir.x;
		int y1 = in_cir.y;

		Circle clock_circle = this->clock_circle;
		clock_circle.radius -= 100;

		// hour angle

		int x2 = x1 + floor(clock_circle.radius * cos(hour_angle));
		int y2 = y1 + floor(clock_circle.radius * sin(hour_angle));

		SDL_SetRenderDrawColor(ren,255,55,55,255);
		SDL_RenderDrawLine(ren,x1,y1,x2,y2);

		// minute hand

		clock_circle.radius += 40;
		x2 = x1 + floor(clock_circle.radius * cos(minute_angle));
		y2 = y1 + floor(clock_circle.radius * sin(minute_angle));

		SDL_SetRenderDrawColor(ren,255,255,255,255);
		SDL_RenderDrawLine(ren,x1,y1,x2,y2);

		// second hand

		clock_circle.radius += 30;
		x2 = x1 + floor(clock_circle.radius * cos(second_angle));
		y2 = y1 + floor(clock_circle.radius * sin(second_angle));

		SDL_SetRenderDrawColor(ren,255,240,220,255);
		SDL_RenderDrawLine(ren,x1,y1,x2,y2);


		SDL_SetRenderDrawColor(ren,255,240,220,255);
		RenderCircle(ren,&in_cir);
	}
public:
	Clock(int cx,int cy,int rad)
	{
		this->clock_circle = (Circle){cx,cy,rad};
	}

	void render(SDL_Renderer *ren)
	{
		this->render_face(ren);
		this->render_hands(ren);
	}
};

int main(int ac,char *av[])
{
	SDL_Init(SDL_INIT_VIDEO);

	SDL_Window *win = SDL_CreateWindow("Clock",WINDOW_X,WINDOW_Y,WINDOW_WIDTH,WINDOW_HEIGHT,SDL_WINDOW_BORDERLESS);
	SDL_Renderer *ren = SDL_CreateRenderer(win,-1,SDL_RENDERER_ACCELERATED);

	enable_transparency(win);

	bool running = true;
	SDL_Event e;

	Clock c = {WINDOW_WIDTH/2,WINDOW_HEIGHT/2,WINDOW_HEIGHT < WINDOW_WIDTH ? WINDOW_HEIGHT/2: WINDOW_WIDTH/2};

	while(running)
	{
		while(SDL_PollEvent(&e))
		{
			if (e.type == SDL_QUIT)
			{
				running = false;
			} else if (e.type == SDL_KEYDOWN && e.key.keysym.sym == SDLK_ESCAPE)
			{
				running = false;
			}
		}
		SDL_SetRenderDrawColor(ren, GetRValue(transparent_colorref), GetGValue(transparent_colorref), GetBValue(transparent_colorref), SDL_ALPHA_OPAQUE);
		SDL_RenderClear(ren);

		c.render(ren);

		SDL_RenderPresent(ren);
		SDL_Delay(17);
	}

	SDL_DestroyRenderer(ren);
	SDL_DestroyWindow(win);
	SDL_Quit();

	return EXIT_SUCCESS;
}
