#include <stdlib.h>
#include <SDL2/SDL.h>
#include <SDL2/SDL_ttf.h>
#include <stdbool.h>

#include "clay.h"
#include "clay_renderer_SDL2.c"

void HandleClayErrors(Clay_ErrorData errorData) {
    printf("%s", errorData.errorText.chars);
}

int main(int ac,char *av[])
{
    SDL_Init(SDL_INIT_EVERYTHING);
    TTF_Init();

    SDL_Window *window = SDL_CreateWindow("editor",100,100,800,800,SDL_WINDOW_SHOWN);
    SDL_Renderer *renderer = NULL;

    renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);
    SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_BLEND);

    TTF_Font *font = TTF_OpenFont("assets/fonts/font.ttf", 16);
    if (!font) {
        fprintf(stderr, "Error: could not load font: %s\n", TTF_GetError());
        return 1;
    }
    

    SDL2_Font fonts[1] = {};

    fonts[0] = (SDL2_Font) {
        .fontId = 0,
        .font = font,
    };
    Clay_SetMeasureTextFunction(&SDL2_MeasureText,&fonts);

    uint64_t totalMemorySize = Clay_MinMemorySize();
    Clay_Arena clayMemory = Clay_CreateArenaWithCapacityAndMemory(totalMemorySize, malloc(totalMemorySize));

    int windowWidth = 0;
    int windowHeight = 0;
    SDL_GetWindowSize(window, &windowWidth, &windowHeight);
    Clay_Initialize(clayMemory, (Clay_Dimensions) { (float)windowWidth, (float)windowHeight }, (Clay_ErrorHandler) { HandleClayErrors, NULL });

    SDL_Event e;
    bool running = true;

    Clay_Vector2 scrollDelta = {};

    while(running)
    {
        SDL_PollEvent(&e);
        if (e.type == SDL_QUIT)
        {
            running = false;
        } else if (e.type == SDL_MOUSEWHEEL)
        {
            scrollDelta.x = e.wheel.x;
            scrollDelta.y = e.wheel.y;
        }

        int mouseX = 0;
        int mouseY = 0;
        Uint32 mouseState = SDL_GetMouseState(&mouseX, &mouseY);
        Clay_Vector2 mousePosition = (Clay_Vector2){ (float)mouseX, (float)mouseY };
        Clay_SetPointerState(mousePosition, mouseState & SDL_BUTTON(1));

        Clay_BeginLayout();

        RenderHome();

        Clay_RenderCommandArray renderCommands = Clay_EndLayout();

        SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
        SDL_RenderClear(renderer);
        Clay_SDL2_Render(renderer, renderCommands, &fonts);
        SDL_RenderPresent(renderer);
    }



    SDL_Quit();
    return (EXIT_SUCCESS);
}