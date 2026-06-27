#include <stdlib.h>
#include <stdio.h>
#include <time.h>
#include <stdbool.h>
#include <SDL2/SDL.h>
#include <SDL2/SDL_render.h>
#include <SDL2/SDL_events.h>
#include "Utils.h"
#include "Ground.h"

int main(int ac,char *av[])
{
    SDL_Init(SDL_INIT_EVERYTHING);

    srand(time(NULL));

    SDL_Window *win = SDL_CreateWindow("HillRider",SDL_WINDOWPOS_CENTERED,SDL_WINDOWPOS_CENTERED,WIN_WIDTH,WIN_HEIGHT,SDL_WINDOW_SHOWN);
    SDL_Renderer *ren = SDL_CreateRenderer(win,-1,SDL_RENDERER_ACCELERATED);

    bool running = true;
    SDL_Event e;

    InitGround(ren);


    while (running)
    {
        while(SDL_PollEvent(&e))
        {
            switch(e.type)
            {
                case SDL_QUIT:
                    running = false;
                    break;
            }
        }
        SDL_SetRenderDrawColor(ren,50,120,150,255);
        SDL_RenderClear(ren);

        RenderGround(ren);

        SDL_RenderPresent(ren);
        SDL_Delay(17);
    }


    SDL_DestroyWindow(win);
    SDL_DestroyRenderer(ren);
    SDL_Quit();
    return (EXIT_SUCCESS);
}