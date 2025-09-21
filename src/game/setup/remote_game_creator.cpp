#include "remote_game_creator.h"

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
    return nullptr;  // TODO
}
