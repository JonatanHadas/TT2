#ifndef _TANK_IMAGES_H
#define _TANK_IMAGES_H

#include "../utils/utils.h"

#include <vector>
#include <memory>

using namespace std;

class TankTexture;

#define GATLING_IMAGE_CNT (3)
#define RAY_GUN_IMAGE_CNT (4)

struct TankImage{
	const TankTexture& texture;
	Texture body;
	Texture cannon;
	Texture gatling[GATLING_IMAGE_CNT];
	Texture laser_gun;
	Texture thick_cannon;
	Texture launcher;
	Texture missile;
	Texture mine_on;
	Texture mine_off;
	Texture ray_gun[RAY_GUN_IMAGE_CNT];
	Texture death_ray;
    Texture broadcast;
    Texture shards;
    Texture icon;
};

class TankTexture{
public:
	virtual TankImage get_tank_image(SDL_Renderer* renderer) const = 0;
	virtual SDL_Color random_color() const = 0;
    virtual void fill(SDL_Renderer* renderer) const = 0;
};

extern const vector<unique_ptr<TankTexture>> TANK_TEXTURES;

#endif
