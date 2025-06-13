#ifndef _SHARD_EFFECT_H
#define _SHARD_EFFECT_H

#include "../../utils/numbers.h"

#include "../utils/effects_manager.h"

#include "tank_images.h"

class ShardEffect : public Effect {
    const Texture& circle_texture;
    EffectsManager& smoke_effects;
    
    const Texture& shards;

    const SDL_Rect source;
    Point start, vector;
    Number smoke_variation;
    double start_angle, angle_change;
    SDL_RendererFlip flip;
    int timer, ttl;
    const int w, h, smoke_radius;

    Point position() const;
    double angle() const;
public:
    ShardEffect(
        const Point& starting_point, const Number& scale,
        const TankImage& tank_image,
        const Texture& circle_texture,
        EffectsManager& smoke_effects
    );

    bool step();
    void draw(SDL_Renderer* renderer);
};

#endif
