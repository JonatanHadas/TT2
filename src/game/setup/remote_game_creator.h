#ifndef _REMOTE_GAME_CREATOR_H
#define _REMOTE_GAME_CREATOR_H

#include "../../network/client/game_client.h"
#include "../interface/game_creator.h"
#include "../interface/observed_game_settings.h"
#include "../interface/game_settings_observer_hub.h"
#include "../logic/game_extrapolator.h"


class RemoteGame : public CreatedGame {
    GameExtrapolator game;
    GameLogicClient& client;
    vector<unique_ptr<PlayerInterface>> interfaces; 
	vector<PlayerInterface*> interface_ptrs;
public:
    RemoteGame(
        const GameSettings& settings,
        const vector<int>& players,
        GameLogicClient& client
    );
    ~RemoteGame();
    
    RemoteGame(RemoteGame&&) = delete;
    RemoteGame(const RemoteGame&) = delete;

    RemoteGame& operator=(RemoteGame&&) = delete;
    RemoteGame& operator=(const RemoteGame&) = delete;

	GameView* get_view();
	const vector<PlayerInterface*>& get_interfaces() const;
	GameAdvancer* get_advancer();
    GameEventListenerHub* get_listener_hub();
};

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
