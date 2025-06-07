#include "fadeout.h"

const SDL_Color COLOR_NONE = {255, 255, 255, 255};

Fadeout::Fadeout(
    const Texture& texture,
    const SDL_Rect& rect,
    int ttl,
    const SDL_Color& color,
    const SDL_Point* end_position,
    int end_w, int end_h
) :
    texture(texture),
    start_rect(rect),
    ttl(ttl),
    timer(0),
    color(color),
    end_rect({
        .x = end_position == NULL ? rect.x : end_position->x,
        .y = end_position == NULL ? rect.y : end_position->y,
        .w = end_w == -1 ? rect.w : end_w,
        .h = end_h == -1 ? rect.h : end_h
    }) {}

bool Fadeout::step(){
    timer++;
    return timer == ttl;
}
void Fadeout::draw(SDL_Renderer* renderer){
    double fraction = (double)timer / ttl;
    SDL_Rect rect = {
        .x = (int)((start_rect.x * (1-fraction)) + (end_rect.x * fraction)),
        .y = (int)((start_rect.y * (1-fraction)) + (end_rect.y * fraction)),
        .w = (int)((start_rect.w * (1-fraction)) + (end_rect.w * fraction)),
        .h = (int)((start_rect.h * (1-fraction)) + (end_rect.h * fraction)),
    };
    
    SDL_SetTextureColorMod(texture.get(), color.r, color.g, color.b);
    SDL_SetTextureAlphaMod(texture.get(), color.a * (1-fraction));
    copy(renderer, texture.get(), rect);
}

SimpleFadeout::SimpleFadeout(
    const Texture& texture,
    const SDL_Rect& rect,
    int ttl,
    const SDL_Color& color,
    const SDL_Point* end_position,
    int end_w, int end_h
) : Fadeout(texture, rect, ttl, color, end_position, end_w, end_h) {}

void SimpleFadeout::copy(SDL_Renderer* renderer, SDL_Texture* texture, const SDL_Rect& rect){
    SDL_RenderCopy(renderer, texture, NULL, &rect);
}

RotatedFadeout::RotatedFadeout(
    const Texture& texture,
    const SDL_Rect& rect,
    int ttl,
    double angle, SDL_RendererFlip flip,
    const SDL_Color& color,
    const SDL_Point* end_position,
    int end_w, int end_h
) : Fadeout(texture, rect, ttl, color, end_position, end_w, end_h), flip(flip), angle(angle) {}

void RotatedFadeout::copy(SDL_Renderer* renderer, SDL_Texture* texture, const SDL_Rect& rect){
    SDL_RenderCopyEx(
        renderer, texture,
        NULL, &rect,
        angle, NULL, flip
    );
}
