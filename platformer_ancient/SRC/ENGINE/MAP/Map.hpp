#ifndef _PLATFORMER_MAP_H_
#define _PLATFORMER_MAP_H_

#include <SDL2/SDL.h>
#include <cstdint>
#include <vector>
#include "../renderer/UI.hpp"
// #include "Utils.hpp"

using namespace std;

#define MAP_IMG_1 "./img/ground1.png"
#define MAP_IMG_2 "./img/ground2.png"

#define MAP_IMG_WIDTH 300

#define GROUND_GRVT 1

#define JOIN_DIR_LEFT 1
#define JOIN_DIR_RIGHT 2

namespace platformer_engine
{

class Map
{
    private:
    static Map* mp;
    
    const uint32_t MAP_IMG_CNT;
    const uint32_t MAP_HEIGHT;


    ImageView *groundImg1;
    ImageView *groundImg2;

    

    Map(SDL_Renderer *ren,uint32_t win_width,uint32_t win_height);

    public:
    vector<SDL_Rect> mapImgs;

    static Map* get(uint32_t win_w=0,uint32_t win_h=0,SDL_Renderer *ren=NULL)
    {
        if (ren == NULL && mp == NULL) return (Map*)-1;

        if (mp == NULL){
            mp = new Map(ren,win_w,win_h);
        }
        return mp;
    }

    void render(SDL_Renderer* ren);
    void generatePath(int dir);
    SDL_Rect collidesTop(SDL_Rect objRect,int vel);
    SDL_Rect collidesBottom(SDL_Rect playerRect,int vel);
    SDL_Rect collidesLeft(SDL_Rect playerRect, int vel);
    SDL_Rect collidesRight(SDL_Rect playerRect, int vel);
    void moveRight(float speed);
    void moveLeft(float speed);
    void moveDown(float speed);
    void moveUp(float speed);
    ~Map();
};


} // namespace platform

#endif