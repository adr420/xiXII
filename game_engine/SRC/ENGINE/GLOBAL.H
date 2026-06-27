#ifndef GLOBAL_H
#define GLOBAL_H

#include "render/render.h"
#include "config/config.h"
#include "input/input.h"
#include "time/time.h"

typedef struct global
{
    Config_State config;
    Input_State input;
    Time_State time;
}Global;

extern Global global;

#endif