
#include "Events.hpp"
#include <iostream>

using namespace std;

namespace platformer_engine
{

PlatformerEvents::PlatformerEvents(SDL_Event *e){
    this->e = e;
}

void PlatformerEvents::OnHitKey(int key,void*(*fn)(void*),void* arg){
    this->hitFn[key] = (void*)fn;
    this->hitArg[key] = arg;
}

void PlatformerEvents::OnLossKey(int key,void*(*fn)(void*),void* arg){
    
}


void PlatformerEvents::OnQuit(void*(*fn)(void*),void *arg){
    this->quitFn = (void*)fn;
    this->quitArg = arg;
}

void PlatformerEvents::OnMouseClick(void*(*fn)(void*),void* arg)
{
    // TODO

}

void PlatformerEvents::OnMouseMove(void*(*fn)(void*),void* arg)
{
    // TODO
}

void PlatformerEvents::HandleEvents(){
    int mx = -1;
    int my = -1;

    int click = SDL_GetMouseState(&mx,&my);


    if (this->e->type == SDL_QUIT)
    {
        if (this->quitFn == NULL) return;

        void* (*fn)(void*) = (void* (*)(void*))this->quitFn;
        this->quitRet = fn(this->quitArg);
    }
    else if (this->e->type == SDL_KEYDOWN)
    {
        int key = e->key.keysym.sym;
        if (key > 255) return;

        this->pressed[key] = 1;
    }
    else if(this->e->type == SDL_KEYUP)
    {
        int key = e->key.keysym.sym;
        if (key > 255) return;
        
        this->pressed[key] = 0;
    }

    



    for (int i = 0; i < 256; i++)
    {
        if (this->pressed[i] && this->hitFn[i] != NULL)
        {
            void* (*fn)(void*) = (void* (*)(void*))hitFn[i];
            this->hitRet[i] = fn(this->hitArg[i]);
        }
    }

}

PlatformerEvents* PlatformerEvents::pv = NULL;

} // namespace platformer_engine