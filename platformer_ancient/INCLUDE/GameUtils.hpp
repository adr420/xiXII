#ifndef _PLATFORMER_GAME_UTILS_H_
#define _PLATFORMER_GAME_UTILS_H_

#define WINDOW_WIDTH 1280
#define WINDOW_HEIGHT 720

namespace platformer 
{

void* moveRight(void*);
void* moveLeft(void*);
void* jump(void*);

void* quit(void*);

} // namespace platformer


#endif