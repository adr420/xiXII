#include "Sound.hpp"
#include <iostream>
#include <SDL2/SDL.h>
#include <SDL2/SDL_mixer.h>
using namespace std;

namespace platformer_engine
{

int PlayMusic(void* data)
{
    PlatformerSound* pl = (PlatformerSound*)data;
    Mix_Music *music = NULL;

    SDL_Log("Music Thread started!");
    while(pl->running)
    {
        if (pl->queue_front < pl->queue_rear)
        {
            music = pl->musicQueue[pl->queue_front];
            pl->queue_front = (pl->queue_front+1)%SOUND_QUEUE_SIZE;
        }

        if (music)
        {
            do{
                Mix_PlayMusic(music,0);
                while(Mix_PlayingMusic() && pl->running);
            }while(pl->loop);

            Mix_FreeMusic(music);
            music = NULL;
        }
    }

    return 0;
}

PlatformerSound::PlatformerSound()
{
    Mix_OpenAudio(44100,MIX_DEFAULT_FORMAT,2,4096);
    this->loop=false;
    this->running=true;
    this->startMusic();
}

Mix_Music* PlatformerSound::loadMusic(const char *src)
{
    Mix_Music *music = Mix_LoadMUS(src);
    return music;
}

void PlatformerSound::startMusic()
{
    this->queue_front = 0;
    this->queue_rear = 0;
    this->playback_thread=SDL_CreateThread(PlayMusic,"PlatformerSound",(void*)this);
}

void PlatformerSound::pushMusic(Mix_Music* mus)
{
    if (Mix_PlayingMusic()) return;
    
    this->musicQueue[this->queue_rear] = mus;
    this->queue_rear = (this->queue_rear+1)%SOUND_QUEUE_SIZE;
}

void PlatformerSound::loopMusic(bool b)
{
    this->loop = b;
}

void PlatformerSound::haltMusic()
{
    this->running = false;
    SDL_DetachThread(this->playback_thread);
    this->playback_thread = NULL;
}

PlatformerSound* PlatformerSound::sp = NULL;
} // namespace platformer_engine