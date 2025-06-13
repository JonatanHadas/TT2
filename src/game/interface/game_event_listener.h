#ifndef _GAME_EVENT_LISTENER_H
#define _GAME_EVENT_LISTENER_H

#include "../data/game_objects.h"

class GameEventListener{
public:
    virtual void round_started() {};
    virtual void player_died(int player) {};
    virtual void player_stuck(int player, const Number& friction) {};
    
    virtual void upgrade_spawned() {};
    virtual void upgrade_taken() {};
    
    virtual void shot_fired(ShotDetails::Type type) {};
    virtual void shot_deflected(ShotDetails::Type type) {};

    virtual void death_ray_loading() {};
    virtual void death_ray_fired() {};

    virtual void missile_timer(const MissileDetails& missile, int target) {};
    virtual void missile_deflected() {};
    
    virtual void mine_placed(const MineDetails& mine) {};
    virtual void mine_activated() {};
    virtual void explosion() {};
};

#endif
