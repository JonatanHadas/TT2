#ifndef _GAME_OBSERVER_HUB_H
#define _GAME_OBSERVER_HUB_H

#include "game_observer.h"

#include <set>

using namespace std;

class GameObserverHub : public GameObserver {
	set<GameObserver*> observers;
protected:
    virtual void init_observer(GameObserver* observer) = 0;
public:
	GameObserverHub();
	
	void add_observer(GameObserver* observer);
	void remove_observer(GameObserver* observer);
	
    void on_new_round(int round, const Maze& maze, const vector<TankState>& tanks);

    void update_tank(int round, int time, int player, const TankState& state, const optional<TankUpgradeState>& upgrade);
    void update_missile(int round, int time, int missile_id, const MissileDetails& state);
    
    void on_upgrade_added(const Upgrade& upgrade);
    void on_upgrade_taken(const Upgrade& upgrade);

    void on_shot_added(int shot_id, int time, const ShotDetails& shot);
    void on_missile_added(int missile_id, int time, const MissileDetails& missile, MissileType type);
    void on_death_ray_added(int death_ray_id, int time, const DeathRayPath& death_ray);
    void on_mine_added(int mine_id, const MineDetails& mine);
    
    void on_explosion(int time, const vector<ShrapnelDetails>& shrapnels);
    
	void on_shot_removed(int shot_id);	
	void on_missile_removed(int missile_id);
	void on_death_ray_removed(int death_ray_id);
    void on_mine_removed(int mine_id);
    
    void on_score_changed(const vector<int>& scores);
    void on_game_over();
};

#endif
