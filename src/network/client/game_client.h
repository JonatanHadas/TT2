#ifndef _GAME_CLIENT_H
#define _GAME_CLIENT_H

#include "settings_client.h"
#include "../utils/client.h"
#include "../utils/packet_router.h"

class GameClient{
    Client client;
    SettingsClient settings;
    PacketRouter router;
    
    void handle_message(const string& packet);
public:
    GameClient(Client&& client, GameSettingsObserver& settings_observer);
    ~GameClient();
    
    GameSettingsManipulator& get_settings_manipulator();

    bool handle_messages();
};

unique_ptr<Client> connect_client(const string& hostname);

#endif
