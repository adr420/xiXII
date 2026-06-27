#include "Map.hpp"
#include "Player.hpp"
#include <iostream>

using namespace std;

namespace platformer_engine
{

Map::Map(SDL_Renderer *ren, uint32_t win_width, uint32_t win_height)
:MAP_IMG_CNT(win_width/MAP_IMG_WIDTH + 10),MAP_HEIGHT(win_height/5)
{
    this->groundImg1 = new ImageView((SDL_Rect){0},MAP_IMG_1,ren);
    this->groundImg2 = new ImageView((SDL_Rect){0},MAP_IMG_1,ren);

    SDL_Rect mapImg;
    for (int i = 0; i < MAP_IMG_CNT; i++)
    {
        mapImg.x = i*MAP_IMG_WIDTH;
        mapImg.y = win_height - ((rand()%2+1)*MAP_HEIGHT);
        mapImg.w = MAP_IMG_WIDTH;
        mapImg.h = MAP_HEIGHT;

        this->mapImgs.push_back(mapImg);
    }

}

void Map::moveLeft(float speed)
{
    if (this->collidesLeft(Entity::get()->getRect(),speed).w != 0)
        return;
    
    for(int i = 0; i < this->mapImgs.size(); i++)
    {
        this->mapImgs[i].x += speed;
    }

    if (this->mapImgs[0].x > 0) 
        this->generatePath(JOIN_DIR_LEFT);
}

void Map::moveRight(float speed)
{
    if (this->collidesRight(Entity::get()->getRect(),speed).w != 0)
        return;

    for(int i = 0; i < this->mapImgs.size(); i++)
    {
        this->mapImgs[i].x -= speed;
    }
    if (this->mapImgs[this->mapImgs.size()-1].x + this->mapImgs[this->mapImgs.size()-1].w < WINDOW_WIDTH) 
        this->generatePath(JOIN_DIR_RIGHT);
}

void Map::moveDown(float speed)
{
    // TODO: Camera programming
}

void Map::moveUp(float speed)
{
    // TODO: Camera programming
}

void Map::generatePath(int dir)
{
    SDL_Rect joinTo;

    if (dir == JOIN_DIR_LEFT)
        joinTo = this->mapImgs[0];
    else if (dir == JOIN_DIR_RIGHT)
        joinTo = this->mapImgs[this->mapImgs.size()-1];

    SDL_Rect temp;
    temp.h = joinTo.h;
    temp.w = joinTo.w;
    if (dir == JOIN_DIR_LEFT)
    {
        temp.x = joinTo.x - joinTo.w;
    }else if (dir == JOIN_DIR_RIGHT)
    {
        temp.x = joinTo.x + joinTo.w;
    }
    temp.y = joinTo.y;
    if (temp.y - temp.h < temp.h)
    {
        temp.y += temp.h;
    } else if(temp.y + temp.h >= WINDOW_HEIGHT)
    {
        temp.y -= temp.h;
    }
    int chance = rand()%3;
    if (chance == 2)
        temp.y -= temp.h;
    else if (chance == 1)
        temp.y += temp.h; 

    

    for (int i = 0; i < 1; i++)
    {
        if (dir == JOIN_DIR_RIGHT)
            this->mapImgs.push_back(temp);

        if (dir == JOIN_DIR_LEFT)
            this->mapImgs.insert(this->mapImgs.begin(),temp);
    }

}


SDL_Rect Map::collidesTop(SDL_Rect playerRect,int vel)
{
    int size = this->mapImgs.size();

    for (int i = 0; i < size; i++)
    {
        if (
            this->mapImgs[i].y <= playerRect.y + playerRect.h + vel
         && this->mapImgs[i].y + this->mapImgs[i].h >= playerRect.y + playerRect.h + vel
         && this->mapImgs[i].x - 20<= playerRect.x  && (this->mapImgs[i].x + this->mapImgs[i].w + 10 >= playerRect.x + playerRect.w
         ))
        {
            return this->mapImgs[i];
        }
    }

    return (SDL_Rect){0};
}

SDL_Rect Map::collidesBottom(SDL_Rect playerRect,int vel)
{
    int size = this->mapImgs.size();

    for (int i = 0; i < size; i++)
    {
        if (this->mapImgs[i].y + this->mapImgs[i].h <= playerRect.y + vel
         && this->mapImgs[i].y + this->mapImgs[i].h <= playerRect.y + playerRect.h + vel
         && this->mapImgs[i].x - 20<= playerRect.x  && (this->mapImgs[i].x + this->mapImgs[i].w + 10 >= playerRect.x + playerRect.w
         ))
        {
            return this->mapImgs[i];
        }
    }

    return (SDL_Rect){0};
}

SDL_Rect Map::collidesLeft(SDL_Rect playerRect,int vel)
{
    int size = this->mapImgs.size();

    for (int i = 0; i < size; i++)
    {
        if (this->mapImgs[i].x + this->mapImgs[i].w >= playerRect.x - vel
         && this->mapImgs[i].x + this->mapImgs[i].w <= playerRect.x + playerRect.w - vel
         && this->mapImgs[i].y <= playerRect.y && this->mapImgs[i].y + this->mapImgs[i].h >= playerRect.y + playerRect.h)
        {
            return this->mapImgs[i];
        }
    }

    return (SDL_Rect){0};
}

SDL_Rect Map::collidesRight(SDL_Rect playerRect,int vel)
{
    int size = this->mapImgs.size();

    for (int i = 0; i < size; i++)
    {
        if (this->mapImgs[i].x <= playerRect.x + playerRect.w + vel
         && this->mapImgs[i].x + this->mapImgs[i].w >= playerRect.x + playerRect.w + vel
         && this->mapImgs[i].y <= playerRect.y && this->mapImgs[i].y + this->mapImgs[i].h >= playerRect.y + playerRect.h)
        {
            return this->mapImgs[i];
        }
    }

    return (SDL_Rect){0};
}

void Map::render(SDL_Renderer* ren)
{
    int size = this->mapImgs.size();

    for (int i = 0; i < size; i++)
    {
        SDL_RenderCopy(ren,this->groundImg1->imgTexture,NULL,&this->mapImgs[i]);
    }
}

Map::~Map()
{

}

Map* Map::mp = NULL;

} // namespace platform