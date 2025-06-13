#ifndef _GAME_EVENT_LISTENER_HUB_H
#define _GAME_EVENT_LISTENER_HUB_H

#include "game_event_listener.h"

#include <set>

using namespace std;

class GameEventListenerHub : public GameEventListener{
	set<GameEventListener*> listeners;
public:
	void add_listener(GameEventListener* listener);
	void remove_listener(GameEventListener* listener);
	void clear_listeners();

    void round_started();
    void player_died(int player);
    void player_stuck(int player, const Number& friction);
    
    void upgrade_spawned();
    void upgrade_taken();
    
    void shot_fired(ShotDetails::Type type);
    void shot_deflected(ShotDetails::Type type);

    void missile_timer(const MissileDetails& missile, int target);
    void missile_deflected();

    void death_ray_loading();
    void death_ray_fired();
    
    void mine_placed(const MineDetails& mine);
    void mine_activated();
    void explosion();
};

#endif
