#ifndef _REMOTE_GAME_CREATOR_H
#define _REMOTE_GAME_CREATOR_H

#include "../interface/game_creator.h"
#include "../interface/observed_game_settings.h"
#include "../interface/game_settings_observer_hub.h"
#include "../../network/client/game_client.h"

class RemoteGameCreator : public GameCreator {
    GameClient client;
    ObservedGameSettings settings;
    GameSettingsObserverHub observer_hub;
public:
    RemoteGameCreator(Client&& client);
    
	GameSettingsView* get_view();
	GameSettingsManipulator* get_manipulator();
	GameSettingsObserverHub* get_observer_hub();
	
	bool is_multi_peer() const;
	
	bool update();
	
	unique_ptr<CreatedGame> create_game();
};

#endif
