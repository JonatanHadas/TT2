#ifndef _POWERUP_IMAGES_H
#define _POWERUP_IMAGES_H

#include "../utils/utils.h"
#include "../../game/data/game_objects.h"

#include <map>

using namespace std;

extern const map<Upgrade::Type, const unique_ptr<Texture>&> UPGRADE_IMAGES;

#endif
