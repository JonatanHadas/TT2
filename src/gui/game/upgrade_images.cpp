#include "upgrade_images.h"

#include "../utils/images.h"

#define UPGRADES "upgrades/"

const map<Upgrade::Type, const unique_ptr<Texture>&> UPGRADE_IMAGES({
	{ Upgrade::Type::GATLING, register_image(UPGRADES "gatling") },
	{ Upgrade::Type::LASER, register_image(UPGRADES "laser") },
	{ Upgrade::Type::BOMB, register_image(UPGRADES "bomb") },
	{ Upgrade::Type::RC_MISSILE, register_image(UPGRADES "rc_missile") },
	{ Upgrade::Type::HOMING_MISSILE, register_image(UPGRADES "homing_missile") },
	{ Upgrade::Type::MINES, register_image(UPGRADES "mine") },
	{ Upgrade::Type::DEATH_RAY, register_image(UPGRADES "deathray") },
});
