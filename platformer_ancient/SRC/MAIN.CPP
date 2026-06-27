#include <iostream>
#include <SDL2/SDL.h>
#include <SDL2/SDL_ttf.h>
#include "GameUtils.hpp"
#include "events/Events.hpp"
#include "renderer/UI.hpp"
#include "map/Map.hpp"
#include "Player.hpp"

using namespace std;
using namespace platformer;
using namespace platformer_engine;

int main(int ac,char *av[])
{
    if(SDL_Init(SDL_INIT_EVERYTHING) != 0)
    {
        cout << "SDL_Error: " << SDL_GetError() << '\n';
        exit(EXIT_FAILURE);
    }
    
    if(TTF_Init() != 0)
    {
        cout << "TTF_Error: " << TTF_GetError() << "\n";
        exit(EXIT_FAILURE);
    }

    // window setup
    SDL_Window *win = SDL_CreateWindow("Platformer",SDL_WINDOWPOS_CENTERED,SDL_WINDOWPOS_CENTERED,WINDOW_WIDTH,WINDOW_HEIGHT,SDL_WINDOW_SHOWN);
    SDL_Renderer *ren = SDL_CreateRenderer(win,-1,SDL_RENDERER_TARGETTEXTURE);
    
    // event setup
    bool running = true;
    SDL_Event e;
    PlatformerEvents *pv = PlatformerEvents::get(&e);
    pv->OnQuit(platformer::quit,&running);
    
    // background image setup
    ImageView bg((SDL_Rect){
        .x=0,.y=0,.w=WINDOW_WIDTH/2,.h=WINDOW_HEIGHT
    },"./img/bg.png",ren);

    // TextView setup
    TextView tv((SDL_Rect){
        .x=40,.y=WINDOW_HEIGHT/3,.w=WINDOW_WIDTH-40,.h=WINDOW_HEIGHT/2
    },"Game Over!",ren);

    // map setup
    srand(time(NULL));
    PlatformerMap *mp = PlatformerMap::get(WINDOW_WIDTH,WINDOW_HEIGHT,ren);
    pv->OnHitKey('d',moveRight); // move right on 'd' key
    pv->OnHitKey('a',moveLeft); // move left on 'a' key
    pv->OnHitKey(' ',jump); // jump on ' ' key

    // player setup
    PlatformerPlayer *pl = PlatformerPlayer::get(ren);

    while (running)
    {
        while (SDL_PollEvent(&e))
            pv->HandleEvents();
        
        SDL_SetRenderDrawColor(ren,92,152,140,255); // Setting bg color
        SDL_RenderClear(ren);
        bg.render(ren);
        

        if (pl->getRect().y > WINDOW_HEIGHT)
        {
            // Game Over
            tv.render(ren); // rendering game over text on game over !!!
        }else {
            pl->render(ren);
            mp->render(ren);
        }
        


        SDL_RenderPresent(ren);
        SDL_Delay(17);
    }


    
    SDL_DestroyWindow(win);
    SDL_DestroyRenderer(ren);
    SDL_Quit();
    return (EXIT_SUCCESS);
}