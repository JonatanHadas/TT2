#ifndef _GAME_CREATOR_H
#define _GAME_CREATOR_H

#include "../interface/game_settings_view.h"
#include "../interface/game_settings_manipulator.h"
#include "../interface/game_settings_observer_hub.h"

#include "../interface/game_view.h"
#include "../interface/player_interface.h"
#include "../interface/game_advancer.h"
#include "../interface/game_event_listener_hub.h"

#include <vector>
#include <memory>

using namespace std;

class CreatedGame{
public:
    virtual ~CreatedGame() = default;
	virtual GameView* get_view() = 0;
	virtual const vector<PlayerInterface*>& get_interfaces() const = 0;
	virtual GameAdvancer* get_advancer() = 0;
    virtual GameEventListenerHub* get_listener_hub() = 0;
};

class GameCreator{
public:
	virtual GameSettingsView* get_view() = 0;
	virtual GameSettingsManipulator* get_manipulator() = 0;
	virtual GameSettingsObserverHub* get_observer_hub() = 0;
	
	virtual bool is_multi_peer() const = 0;
	
	virtual bool update() = 0;
	
	virtual unique_ptr<CreatedGame> create_game() = 0;
};

#endif
