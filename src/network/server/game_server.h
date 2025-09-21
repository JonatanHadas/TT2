#ifndef _GAME_SERVER_H
#define _GAME_SERVER_H

#include "../utils/server.h"
#include "../utils/packet_router.h"

#include "../../game/setup/game_settings_manager.h"

#include <memory>
#include <map>

class GameServerPeer{
    PacketRouter router;
public:
    GameServerPeer(Peer& peer, GameSettingsManager& settings);
    
    void handle_message(const string& packet);
};

class GameServer{
    Server server;
    map<Peer*, unique_ptr<GameServerPeer>> peers;
    GameSettingsManager settings;
    
    void handle_connection(Peer* peer);
    void handle_disconnection(Peer* peer);
    void handle_message(const string& packet, Peer* peer);
public:
    GameServer();
    
    void serve(int interval);
};

#endif
