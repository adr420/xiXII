#include "Player.hpp"
#include "GameUtils.hpp"
#include "Map.hpp"
#include <iostream>

using namespace std;
using namespace platformer_engine;

namespace platformer
{

PlatformerPlayer::PlatformerPlayer(SDL_Renderer *ren)
{
    this->left_image = new ImageView((SDL_Rect){0},PLAYER_LEFT_IMG,ren);
    this->right_image = new ImageView((SDL_Rect){0},PLAYER_RIGHT_IMG,ren);

    PlatformerMap *mp = PlatformerMap::get();

    this->srcRect = {
        .x=4,
        .y=0,
        .w=18,
        .h=28
    };
    this->dstRect = {
        .x=WINDOW_WIDTH/5,
        .y=mp->mapImgs[0].y-PLAYER_HEIGHT,
        .w=PLAYER_WIDTH,
        .h=PLAYER_HEIGHT
    };

    this->dir = PLAYER_LEFT_DIR;
    this->jumping = false;

}

SDL_Rect PlatformerPlayer::getRect()
{
    return this->dstRect;
}

void PlatformerPlayer::moveLeft()
{
    static int frame = 0;
    static uint64_t oldTicks = 0;
    uint64_t currTicks = SDL_GetTicks64();

    uint64_t delay = currTicks - oldTicks;

    if (delay > ANIME_DELAY){
        if(frame == 0)
        {
            this->srcRect = {
                .x=4,
                .y=0,
                .w=18,
                .h=28
            };
        }
        else if (frame < 6)
        {
            this->srcRect.x += PLAYER_FRAME_DIFF + PLAYER_IMG_WIDTH;
        }else
        {
            this->srcRect = {
                .x=PLAYER_EX - PLAYER_IMG_WIDTH,
                .y=0,
                .w=18,
                .h=28
            };
        }

        frame = (frame+1)%7;
        oldTicks = currTicks;
    }
    this->dir = PLAYER_LEFT_DIR;
}

void PlatformerPlayer::moveRight()
{
    static int frame = 0;
    static uint64_t oldTicks = 0;
    uint64_t currTicks = SDL_GetTicks64();

    uint64_t delay = currTicks - oldTicks;

    if (delay > ANIME_DELAY){
        if(frame == 0)
        {
            this->srcRect = {
                .x=4,
                .y=0,
                .w=18,
                .h=28
            };
        }
        else if (frame < 6)
        {
            this->srcRect.x += PLAYER_FRAME_DIFF + PLAYER_IMG_WIDTH;
        }else
        {
            this->srcRect = {
                .x=PLAYER_EX - PLAYER_IMG_WIDTH,
                .y=0,
                .w=18,
                .h=28
            };
        }

        frame = (frame+1)%7;
        oldTicks = currTicks;
    }
    this->dir = PLAYER_RIGHT_DIR;
}

void PlatformerPlayer::jump()
{
    this->jumping = true;
}

void PlatformerPlayer::climb()
{
    // TODO: climb
}

void PlatformerPlayer::render(SDL_Renderer* ren)
{
    static float accn = PLAYER_JUMP_ACC;
    static float vel = GROUND_GRVT;
    PlatformerMap *mp = PlatformerMap::get();

    if (this->jumping)
    {
        accn += (float)GROUND_GRVT;
        if (vel < 15)
        vel += (float)accn/4;
        this->dstRect.y += vel;

        SDL_Rect r = mp->collidesTop(this->dstRect,vel);
        if (vel > 0 && r.w != 0)
        {
            accn = PLAYER_JUMP_ACC;
            vel = GROUND_GRVT;
            this->jumping = false;
            this->dstRect.y = r.y - this->dstRect.h;
        }
    } else {
        SDL_Rect r = mp->collidesTop(this->dstRect,vel);
        if (r.w == 0)
        {
            this->dstRect.y += vel;
            vel += GROUND_GRVT;
        }else 
        {
            vel = GROUND_GRVT;
            this->dstRect.y = r.y - this->dstRect.h;
        }

       
    }

    if (this->dir == PLAYER_LEFT_DIR)
        SDL_RenderCopy(ren,this->left_image->imgTexture,&this->srcRect,&this->dstRect);
    
    else
        SDL_RenderCopy(ren,this->right_image->imgTexture,&this->srcRect,&this->dstRect);
}


PlatformerPlayer::~PlatformerPlayer()
{

}

PlatformerPlayer* PlatformerPlayer::pp = NULL;

} // namespace platform