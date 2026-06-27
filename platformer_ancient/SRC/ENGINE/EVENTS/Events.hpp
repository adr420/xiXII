#ifndef _PLATFORMER_EVENTS_H_
#define _PLATFORMER_EVENTS_H_

#include <SDL2/SDL_events.h>

namespace platformer_engine
{

class PlatformerEvents
{
    private:

    static PlatformerEvents* pv;
    SDL_Event *e;
    PlatformerEvents(SDL_Event*);

    // quit events
    void* quitFn = NULL;
    void* quitArg = NULL;

    // keyboard events
    char pressed[256]={0};
    void* hitFn[256] = {NULL};
    void* hitArg[256] = {NULL};

    // mouse events
    
    public:

    void* quitRet = NULL;
    void* hitRet[256] = {NULL};

    static PlatformerEvents* get(SDL_Event* e = NULL){
        if (e == NULL && pv == NULL) return (PlatformerEvents*)-1;
        if (pv == NULL) pv = new PlatformerEvents(e);

        return pv;
    }

    void OnHitKey(int,void*(*fn)(void*),void* arg = NULL);
    void OnLossKey(int,void*(*fn)(void*),void* arg = NULL);
    void OnQuit(void*(*fn)(void*),void* arg = NULL);
    void OnMouseClick(void*(*fn)(void*),void* arg = NULL);
    void OnMouseMove(void*(*fn)(void*),void* arg = NULL);

    void HandleEvents();
};


} // namespace platformer_engine

#endif