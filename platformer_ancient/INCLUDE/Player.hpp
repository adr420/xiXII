#ifndef _PLATFORMER_PLAYER_H_
#define _PLATFORMER_PLAYER_H_

#include <SDL2/SDL.h>
#include "UI.hpp"
// pos diff 14px
// w-h = 18 28
// sx=4
// ex=220 - 6

#define PLAYER_LEFT_IMG "./img/character_left.png"
#define PLAYER_RIGHT_IMG "./img/character_right.png"

#define PLAYER_IMG_WIDTH 18
#define PLAYER_IMG_HEIGHT 28

#define PLAYER_EX 214
#define PLAYER_SX 4

#define PLAYER_FRAME_DIFF 14

#define PLAYER_LEFT_DIR 1
#define PLAYER_RIGHT_DIR 2

#define PLAYER_WIDTH (PLAYER_IMG_WIDTH*2)
#define PLAYER_HEIGHT (PLAYER_IMG_HEIGHT*2)

#define ANIME_DELAY 40 //ms

#define PLAYER_JUMP_ACC -12

namespace platformer
{

class PlatformerPlayer
{
    private:
    static PlatformerPlayer* pp;
    ImageView *left_image;
    ImageView *right_image;
    
    SDL_Rect srcRect;
    SDL_Rect dstRect;

    int dir;
    bool jumping;

    PlatformerPlayer(SDL_Renderer *ren);

    public:
    static PlatformerPlayer* get(SDL_Renderer *ren=NULL)
    {
        if (ren == NULL && pp == NULL) return (PlatformerPlayer*)-1;

        if (pp == NULL){
            pp = new PlatformerPlayer(ren);
        }
        return pp;
    }

    void render(SDL_Renderer* ren);
    SDL_Rect getRect();
    void moveLeft();
    void moveRight();
    void jump();
    void climb();
    ~PlatformerPlayer();
};



} // namespace platform

#endif