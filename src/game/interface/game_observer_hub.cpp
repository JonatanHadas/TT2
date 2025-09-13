#include "game_observer_hub.h"

GameObserverHub::GameObserverHub(){}

void GameObserverHub::add_observer(GameObserver* observer){
    init_observer(observer);
	observers.insert(observer);
}
void GameObserverHub::remove_observer(GameObserver* observer){
	observers.erase(observer);
}

void GameObserverHub::on_new_round(int round, const Maze& maze, const vector<TankState>& tanks){
	for(auto observer: observers) observer->on_new_round(round, maze, tanks);
}

void GameObserverHub::update_tank(int round, int time, int player, const TankState& state, const optional<TankUpgradeState>& upgrade){
	for(auto observer: observers) observer->update_tank(round, time, player, state, upgrade);
}
void GameObserverHub::update_missile(int round, int time, int missile_id, const MissileDetails& state){
	for(auto observer: observers) observer->update_missile(round, time, missile_id, state);
}

void GameObserverHub::on_upgrade_added(const Upgrade& upgrade){
	for(auto observer: observers) observer->on_upgrade_added(upgrade);
}
void GameObserverHub::on_upgrade_taken(const Upgrade& upgrade){
	for(auto observer: observers) observer->on_upgrade_taken(upgrade);
}

void GameObserverHub::on_shot_added(int shot_id, int time, const ShotDetails& shot){
	for(auto observer: observers) observer->on_shot_added(shot_id, time, shot);
}
void GameObserverHub::on_missile_added(int missile_id, int time, const MissileDetails& missile, MissileType type){
	for(auto observer: observers) observer->on_missile_added(missile_id, time, missile, type);
}
void GameObserverHub::on_death_ray_added(int death_ray_id, int time, const DeathRayPath& death_ray){
	for(auto observer: observers) observer->on_death_ray_added(death_ray_id, time, death_ray);
}
void GameObserverHub::on_mine_added(int mine_id, const MineDetails& mine){
	for(auto observer: observers) observer->on_mine_added(mine_id, mine);
}

void GameObserverHub::on_explosion(int time, const vector<ShrapnelDetails>& shrapnels){
	for(auto observer: observers) observer->on_explosion(time, shrapnels);
}
    
void GameObserverHub::on_shot_removed(int shot_id){
	for(auto observer: observers) observer->on_shot_removed(shot_id);
}
void GameObserverHub::on_missile_removed(int missile_id){
	for(auto observer: observers) observer->on_missile_removed(missile_id);
}
void GameObserverHub::on_death_ray_removed(int death_ray_id){
	for(auto observer: observers) observer->on_death_ray_removed(death_ray_id);
}
void GameObserverHub::on_mine_removed(int mine_id){
	for(auto observer: observers) observer->on_mine_removed(mine_id);
}

void GameObserverHub::on_score_changed(const vector<int>& scores){
    for(auto observer: observers) observer->on_score_changed(scores);
}
void GameObserverHub::on_game_over(){
    for(auto observer: observers) observer->on_game_over();
}
