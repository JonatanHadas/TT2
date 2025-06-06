#include "local_game_creator.h"

#include "../data/default_settings.h"

LocalGame::LocalGame(
	const GameSettings& settings,
	const vector<int>& players
) : game(
        MazeGeneration::EXPAND_TREE,
		settings.scores,
        settings.allowed_upgrades,
        settings.get_teams(),
        settings.get_team_num()
	) {
	
	for(auto player: players){
		interfaces.push_back(&game.get_player_interface(player));
	}
}

GameView* LocalGame::get_view(){
	return &game;
}

const vector<PlayerInterface*>& LocalGame::get_interfaces() const {
	return interfaces;
}

GameAdvancer* LocalGame::get_advancer(){
	return &game;
}

GameEventListenerHub* LocalGame::get_listener_hub(){
    return &game;
}

LocalGameCreator::LocalGameCreator() :
	manager(DEFAULT_SETTINGS){

	peer = manager.create_peer();
}

GameSettingsView* LocalGameCreator::get_view(){
	return peer;
}

GameSettingsManipulator* LocalGameCreator::get_manipulator(){
	return peer;
}

GameSettingsObserverHub* LocalGameCreator::get_observer_hub(){
	return peer;
}

bool LocalGameCreator::is_multi_peer() const{
	return false;
}

bool LocalGameCreator::update(){
	if(manager.get_all_starting()) manager.start_all();
	return true;
}

unique_ptr<CreatedGame> LocalGameCreator::create_game(){
	return make_unique<LocalGame>(manager.get_settings(), peer->get_my_players());
}
