#ifndef _GAME_OBSERVER_H
#define _GAME_OBSERVER_H

#include "../data/game_objects.h"

#include <optional>

using namespace std;

class GameObserver{
public:
    virtual void on_new_round(int round, const Maze& maze, const vector<TankState>& tanks) {};

    virtual void update_tank(int round, int time, int player, const TankState& state, const optional<TankUpgradeState>& upgrade) {};
    virtual void update_missile(int round, int time, int missile_id, const MissileDetails& state) {};
    
    virtual void on_upgrade_added(const Upgrade& upgrade) {};
    virtual void on_upgrade_taken(const Upgrade& upgrade) {};
    
    virtual void on_shot_added(int shot_id, int time, const ShotDetails& shot) {};
    virtual void on_missile_added(int missile_id, int time, const MissileDetails& missile, MissileType type) {};
    virtual void on_death_ray_added(int death_ray_id, int time, const DeathRayPath& death_ray) {};
    virtual void on_mine_added(int mine_id, const MineDetails& mine) {};
    
    virtual void on_explosion(int time, const vector<ShrapnelDetails>& shrapnels) {};
    
	virtual void on_shot_removed(int shot_id) {};
	virtual void on_missile_removed(int missile_id) {};
	virtual void on_death_ray_removed(int death_ray_id) {};
    virtual void on_mine_removed(int mine_id) {};
    
    virtual void on_score_changed(const vector<int>& scores) {};
    virtual void on_game_over() {};
};

#endif
