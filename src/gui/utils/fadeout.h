#ifndef _FADEOUT_H
#define _FADEOUT_H

#include "utils.h"
#include "effects_manager.h"

extern const SDL_Color COLOR_NONE;

class Fadeout : public Effect {
    const Texture& texture;
    const int ttl;
    int timer;
    
    const SDL_Color color;
    
    const SDL_Rect start_rect, end_rect;
protected:
    virtual void copy(SDL_Renderer* renderer, SDL_Texture* texture, const SDL_Rect& rect) = 0;
public:
    Fadeout(
        const Texture& texture,
        const SDL_Rect& rect,
        int ttl,
        const SDL_Color& color = COLOR_NONE,
        const SDL_Point* end_position = NULL,
        int end_w = -1, int end_h = -1
    );

    bool step();
    void draw(SDL_Renderer* renderer);
};

class SimpleFadeout : public Fadeout{
protected:
    void copy(SDL_Renderer* renderer, SDL_Texture* texture, const SDL_Rect& rect);
public:
    SimpleFadeout(
        const Texture& texture,
        const SDL_Rect& rect,
        int ttl,
        const SDL_Color& color = COLOR_NONE,
        const SDL_Point* end_position = NULL,
        int end_w = -1, int end_h = -1
    );
};

class RotatedFadeout : public Fadeout{
    const SDL_RendererFlip flip;
    const double angle;
protected:
    void copy(SDL_Renderer* renderer, SDL_Texture* texture, const SDL_Rect& rect);
public:
    RotatedFadeout(
        const Texture& texture,
        const SDL_Rect& rect,
        int ttl,
        double angle, SDL_RendererFlip flip = SDL_FLIP_NONE,
        const SDL_Color& color = {255, 255, 255, 255},
        const SDL_Point* end_position = NULL,
        int end_w = -1, int end_h = -1
    );
};

#endif
