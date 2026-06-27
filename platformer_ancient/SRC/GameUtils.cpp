#include "GameUtils.hpp"
#include "Map.hpp"
#include "Player.hpp"
#include "Sound.hpp"
#include <iostream>

using namespace std;
using namespace platformer_engine;

namespace platformer
{


void* moveRight(void* data)
{
    PlatformerMap* mp = PlatformerMap::get();
    mp->moveRight(6);

    PlatformerPlayer* pl = PlatformerPlayer::get();
    pl->moveRight();

    PlatformerSound* sn = PlatformerSound::get();
    sn->pushMusic(sn->loadMusic("./sound/running.mp3"));

    return NULL;
}


void* moveLeft(void* data)
{
    PlatformerMap* mp = PlatformerMap::get();
    mp->moveLeft(6);

    PlatformerPlayer* pl = PlatformerPlayer::get();
    pl->moveLeft();

    PlatformerSound* sn = PlatformerSound::get();
    sn->pushMusic(sn->loadMusic("./sound/running.mp3"));

    return NULL;
}

void *jump(void* data)
{
    PlatformerPlayer* pl = PlatformerPlayer::get();
    pl->jump();


    return NULL;
}


void* quit(void* arg)
{
    cout << "Exiting the program!" << endl;
    (*(bool*)arg) = false;

    return NULL;
}



} // namespace platformer