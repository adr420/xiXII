#ifndef _PLATFORMER_SOUND_H_
#define _PLATFORMER_SOUND_H_

#include <SDL2/SDL.h>
#include <SDL2/SDL_mixer.h>

#define SOUND_QUEUE_SIZE 256

namespace platformer_engine
{

int PlayMusic(void* data);

class PlatformerSound
{
    private:

    static PlatformerSound *sp;
    Mix_Music* musicQueue[SOUND_QUEUE_SIZE];
    int queue_rear,queue_front;
    bool loop;
    bool running;
    SDL_Thread *playback_thread;

    PlatformerSound();
    

    public:

    static PlatformerSound* get()
    {
        if (sp == NULL)
            sp = new PlatformerSound();
        
        return sp;
    }
    friend int PlayMusic(void* data);
    Mix_Music* loadMusic(const char* src);
    void pushMusic(Mix_Music* mus);
    void startMusic();
    void loopMusic(bool b);
    void haltMusic();
};


} // namespace platformer_engine

#endif