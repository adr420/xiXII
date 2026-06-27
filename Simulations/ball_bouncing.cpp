#include <iostream>
#include <cstdlib>
#include <cmath>
#include <array>
#include <SDL2/SDL.h>
#include <SDL2/SDL_mixer.h>
#include <SDL2/SDL_ttf.h>
using namespace std;

#define WINDOW_WIDTH (1920/2)
#define WINDOW_HEIGHT (1080/2)


typedef struct vector2d
{
	long double x;
	long double y;
}Vec2;

Vec2 vec2_add(Vec2 a,Vec2 b)
{
	return (Vec2) {
		a.x+b.x,a.y+b.y
	};
}

Vec2 vec2_scale(Vec2 a,int scale)
{
	return (Vec2) {
		a.x*scale,a.y*scale
	};
}
// Vec2 definition ends

typedef struct ball
{
	int radius;
	Vec2 position;
	Vec2 velocity;
	Vec2 acceleration;
}Ball;

void UpdateBall(Ball *b, int time)
{
	Vec2 velocity = vec2_scale(b->acceleration,time);
	b->velocity = vec2_add(b->velocity,velocity);

	Vec2 displacement = vec2_scale(b->velocity,time);
	b->position = vec2_add(b->position,displacement);
}

void RenderBall(SDL_Renderer *ren,Ball *b)
{
	int cx = (int)b->position.x;
	int cy = (int)b->position.y;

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



// Ball definition ends

#define g 0.00098

int main(int ac,char *av[])
{
    SDL_Init(SDL_INIT_VIDEO);
    TTF_Init();

    SDL_Window *win = SDL_CreateWindow("window",SDL_WINDOWPOS_CENTERED,SDL_WINDOWPOS_CENTERED,WINDOW_WIDTH,WINDOW_HEIGHT,SDL_WINDOW_SHOWN);
    SDL_Renderer *ren = SDL_CreateRenderer(win,-1,SDL_RENDERER_ACCELERATED);


    bool running = true;
    SDL_Event e;

    uint64_t time = SDL_GetTicks();
    uint64_t delta = 0;

    int mx = -1, my = -1, click = -1;

    array<Ball,2> balls;

    balls[0] = {
    	.radius=20,
    	.position=(Vec2){WINDOW_WIDTH/2 - 100,WINDOW_HEIGHT/2 - 100},
    	.velocity=(Vec2){0,0},
    	.acceleration=(Vec2){0,0.01}
    };

    balls[1] = {
    	.radius=40,
    	.position=(Vec2){WINDOW_WIDTH/2 + 100,WINDOW_HEIGHT/2 - 100},
    	.velocity=(Vec2){0,0},
    	.acceleration=(Vec2){0,0.01}
    };

    while(running)
	{
		SDL_PollEvent(&e);
		click = SDL_GetMouseState(&mx,&my);

		if (e.type ==  SDL_QUIT)
			running = false;

		SDL_SetRenderDrawColor(ren,24,24,24,0);
		SDL_RenderClear(ren);
		delta = SDL_GetTicks() - time;
		// update start

		if (click == 1)
		{
			balls[0].position.x = mx;
			balls[0].position.y = my;
			balls[0].acceleration.y = (WINDOW_HEIGHT - my) / 20000.0;

			cout << balls[0].acceleration.y << endl;
		} else
		{
			for (Ball &ball: balls)
			{
				Vec2 &ball_pos = ball.position;
				Vec2 &ball_acc = ball.acceleration;
				Vec2 &ball_vel = ball.velocity;

				if (ball_pos.y + ball.radius > WINDOW_HEIGHT)
				{
					ball_pos.y = WINDOW_HEIGHT - ball.radius;
					ball_vel.y = 0;
					ball_acc.y = -abs(ball_acc.y)/2.5;
				}
				UpdateBall(&ball,delta);

				if (ball_pos.y + ball.radius < WINDOW_HEIGHT) // gravity only act when ball is above ground
					ball_acc.y += g;

				if (abs((ball_pos.y + ball.radius) - WINDOW_HEIGHT) < ball.radius/100.0) // if ball is too close to floor stop acceleration
				{
					ball_pos.y = WINDOW_HEIGHT - ball.radius;
					ball_vel.y = 0;
					ball_acc.y = 0;
				}
			}
		}

		// update end
		for (Ball &ball: balls)
		{
			SDL_SetRenderDrawColor(ren,250,250,0,255);
			RenderBall(ren,&ball);
		}
		SDL_RenderPresent(ren);
		time = SDL_GetTicks();
		SDL_Delay(17);
	}

    SDL_Quit();
    return EXIT_SUCCESS;
}
