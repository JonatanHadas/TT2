#include "game_event_listener_hub.h"

void GameEventListenerHub::add_listener(GameEventListener* listener){
	listeners.insert(listener);
}

void GameEventListenerHub::remove_listener(GameEventListener* listener){
	listeners.erase(listener);
}

void GameEventListenerHub::clear_listeners(){
	listeners.clear();
}

void GameEventListenerHub::round_started(){
    for(auto listener: listeners) listener->round_started();
}
void GameEventListenerHub::player_died(int player){
    for(auto listener: listeners) listener->player_died(player);
}
void GameEventListenerHub::player_stuck(int player, const Number& friction){
    for(auto listener: listeners) listener->player_stuck(player, friction);
}

void GameEventListenerHub::upgrade_spawned(){
    for(auto listener: listeners) listener->upgrade_spawned();
}
void GameEventListenerHub::upgrade_taken(){
    for(auto listener: listeners) listener->upgrade_taken();
}

void GameEventListenerHub::shot_fired(ShotDetails::Type type){
    for(auto listener: listeners) listener->shot_fired(type);
}
void GameEventListenerHub::shot_deflected(ShotDetails::Type type){
    for(auto listener: listeners) listener->shot_deflected(type);
}

void GameEventListenerHub::missile_timer(const MissileDetails& missile, int target){
    for(auto listener: listeners) listener->missile_timer(missile, target);
}
void GameEventListenerHub::missile_deflected(){
    for(auto listener: listeners) listener->missile_deflected();
}

void GameEventListenerHub::death_ray_loading(){
    for(auto listener: listeners) listener->death_ray_loading();
}
void GameEventListenerHub::death_ray_fired(){
    for(auto listener: listeners) listener->death_ray_fired();
}

void GameEventListenerHub::mine_placed(const MineDetails& mine){
    for(auto listener: listeners) listener->mine_placed(mine);
}
void GameEventListenerHub::mine_activated(){
    for(auto listener: listeners) listener->mine_activated();
}
void GameEventListenerHub::explosion(){
    for(auto listener: listeners) listener->explosion();
}
