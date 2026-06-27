#ifndef _PLATFORMER_UI_H_
#define _PLATFORMER_UI_H_

#include <SDL2/SDL.h>

namespace platformer_engine
{

class UIComponent
{
    protected:
    SDL_Rect bounds;

    public:
    UIComponent(SDL_Rect bounds);
    virtual void render(SDL_Renderer*)=0;
};

class ImageView: public UIComponent
{
    public:
    SDL_Texture* imgTexture;
    SDL_Rect* srcRect;

    public:
    ImageView(SDL_Rect bounds,const char *src,SDL_Renderer* ren);
    void loadImage(SDL_Renderer* ren,const char *src);
    void render(SDL_Renderer* ren);
    ~ImageView();
};


class TextView: public UIComponent
{
    public:
    SDL_Texture* txtTexture;
    
    public:
    TextView(SDL_Rect bounds,const char *text,SDL_Renderer *ren);
    void loadText(SDL_Renderer* ren,const char *text,int size=24,SDL_Color color={255,255,255,255});
    void render(SDL_Renderer* ren);
    ~TextView();

};

class ButtonView: public UIComponent
{
    private:
    SDL_Texture* btnTexture;
    
    public:
    
};

class TextInputView: public UIComponent
{
    // TODO
};

class View: public UIComponent
{
    private:
    
    public:
};

} // namespace platformer


#endif