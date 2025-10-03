#include "remote_game_creator.h"

static inline vector<PlayerInterface*> get_players(GameExtrapolator& game, const vector<int>& players){
    vector<PlayerInterface*> interfaces;
    for(auto player: players) interfaces.push_back(&game.get_player_interface(player));
    return interfaces;
}

RemoteGame::RemoteGame(
    const GameSettings& settings,
    const vector<int>& players,
    GameLogicClient& client
) :
    client(client),
    game(settings.team_names.size(), settings.teams.size()),
    interfaces(client.link_game(game, get_players(game, players))) {
    
    for(auto& player_interface: interfaces){
        interface_ptrs.push_back(player_interface.get());
    }
}
RemoteGame::~RemoteGame(){
    client.unlink_game(game);
}

GameView* RemoteGame::get_view(){
    return &game;
}
const vector<PlayerInterface*>& RemoteGame::get_interfaces() const{
    return interface_ptrs;
}
GameAdvancer* RemoteGame::get_advancer(){
    return &game;
}
GameEventListenerHub* RemoteGame::get_listener_hub(){
    return &game;
}


RemoteGameCreator::RemoteGameCreator(Client&& client) :
    observer_hub(&settings),
    client(move(client), observer_hub) {

    observer_hub.add_observer(&settings);
}

GameSettingsView* RemoteGameCreator::get_view(){
    return &settings;
}
GameSettingsManipulator* RemoteGameCreator::get_manipulator(){
    return &client.get_settings_manipulator();
}
GameSettingsObserverHub* RemoteGameCreator::get_observer_hub(){
    return &observer_hub;
}

bool RemoteGameCreator::is_multi_peer() const{
    return true;
}

bool RemoteGameCreator::update(){
    return client.handle_messages();
}

unique_ptr<CreatedGame> RemoteGameCreator::create_game(){
    return make_unique<RemoteGame>(settings.get_settings(), settings.get_my_players(), client.get_game_client());
}
