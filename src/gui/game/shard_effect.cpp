#include "shard_effect.h"

#include <math.h>

#include "../utils/fadeout.h"

#include "../../utils/utils.h"
#include "../../game/logic/geometry.h"

static const int SHARD_SRC_W = 7;
static const int SHARD_SRC_H = 15;
static const int SHARD_NUM_X = 3;
static const int SHARD_NUM_Y = 2;

static const Number SHARD_W = Number(3 * SHARD_SRC_W) / 200;
static const Number SHARD_H = Number(3 * SHARD_SRC_H) / 200;

static const int MIN_SHARD_TIME = 60;
static const int MAX_SHARD_TIME = 80;

static const int SMOKE_TTL = 10;
static const int SMOKE_PER_STEP = 3;

static const Number TANK_EXPLOSION_RADIUS = 1;
static const Number SMOKE_VARIATION = Number(1)/10;
static const Number SMOKE_RADIUS = Number(1)/30;

static bool coin(){
    return rand_range(0, 2) == 0;
}

static Number random_radius(){
    return sqrt((double)Number::random(0, 1));
}

ShardEffect::ShardEffect(
    const Point& starting_point, const Number& scale,
    const TankImage& tank_image,
    const Texture& circle_texture,
    EffectsManager& smoke_effects
) : 
    start(starting_point),
    vector(random_direction() * random_radius() * scale * TANK_EXPLOSION_RADIUS),
    smoke_variation(scale * SMOKE_VARIATION),
    start_angle(Number::random(-180, 180)),
    angle_change(Number::random(-360, 360)),
    source({
        .x = rand_range(0, SHARD_NUM_X) * SHARD_SRC_W,
        .y = rand_range(0, SHARD_NUM_Y) * SHARD_SRC_H,
        .w = SHARD_SRC_W, .h = SHARD_SRC_H
    }),
    w(SHARD_W * scale), h(SHARD_H * scale),
    smoke_radius(SMOKE_RADIUS * scale),
    flip(coin() ? SDL_FLIP_NONE : SDL_FLIP_VERTICAL),
    timer(0), ttl(rand_range(MIN_SHARD_TIME, MAX_SHARD_TIME)),
    shards(tank_image.shards),
    circle_texture(circle_texture),
    smoke_effects(smoke_effects) {}

template<typename T>
static T fraction(int timer, int total){
    T fraction = timer;
    fraction /= total;
    
    fraction = 1 - fraction;
    return 1 - fraction * fraction * fraction;
}

Point ShardEffect::position() const{
    return start + vector * fraction<Number>(timer, ttl);
}

double ShardEffect::angle() const{
    return start_angle + angle_change * fraction<double>(timer, ttl);
}

bool ShardEffect::step(){
    int radius = smoke_radius * (ttl - timer) / ttl;
    auto variation = smoke_variation * (ttl - timer) / ttl;
    int alpha = 128 * (ttl - timer) / ttl;
    for(int i = 0; i < SMOKE_PER_STEP; i++){
        auto pos = position();

        SDL_Rect rect = {
            .x = pos.x - radius,
            .y = pos.y - radius,
            .w = 2*radius,
            .h = 2*radius
        };

        pos += random_direction() * random_radius() * variation;
        SDL_Point end = {
            .x = pos.x - radius,
            .y = pos.y - radius
        };
        
        SDL_Color color = {
            .r = 128, .g = 128, .b = 128,
            .a = (unsigned char)(alpha),
        };
        
        smoke_effects.add_effect(make_unique<SimpleFadeout>(
            circle_texture, rect,
            SMOKE_TTL, color,
            &end
        ));
    }

    timer++;

    return timer > ttl;
}

void ShardEffect::draw(SDL_Renderer* renderer){
    auto pos = position();
    
    SDL_Rect rect;
    rect.w = w;
    rect.h = h;
    rect.x = pos.x - w / 2;
    rect.y = pos.y - h / 2;
    
    SDL_SetTextureAlphaMod(shards.get(), 255 * (ttl - timer) / ttl);
    SDL_RenderCopyEx(
        renderer, shards.get(),
        &source, &rect,
        angle(), NULL,
        flip
    );
}
