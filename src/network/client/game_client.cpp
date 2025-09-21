#include "game_client.h"
#include "../protocol.h"

#include <sstream>

static inline map<unsigned char, unique_ptr<PacketHandler>> create_handlers(GameSettingsObserver& observer){
    map<unsigned char, unique_ptr<PacketHandler>> handlers;
    handlers.insert({(unsigned char)MessageType::SETTINGS, SettingsClient::create_handler(observer)});
    return handlers;
}

GameClient::GameClient(Client&& client, GameSettingsObserver& settings_observer) :
    client(move(client)),
    settings(client),
    router(create_handlers(settings_observer)) {}
    
GameClient::~GameClient(){
    client.close();
}

void GameClient::handle_message(const string& packet){
    istringstream data(packet);
    router.handle_message(data);
}

bool GameClient::handle_messages(){
	bool idle = false;
	ReceivedMsg message;
	while(!idle){
		if(client.recv(0, message, idle)){
			handle_message(message.msg);
		}
	}
    return client.is_open();
}

GameSettingsManipulator& GameClient::get_settings_manipulator(){
    return settings;
}

unique_ptr<Client> connect_client(const string& hostname){
	ENetAddress address;
	if(enet_address_set_host(&address, hostname.c_str()) < 0){
		return nullptr;
	}
	
	address.port = PORT;
	
	return make_unique<Client>(address, (channel_id_t)ChannelId::COUNT);
}