#ifndef _GAME_SERVER_H
#define _GAME_SERVER_H

#include "settings_server.h"
#include "game_logic_server.h"

#include "../utils/server.h"
#include "../utils/packet_router.h"

#include "../../game/setup/game_settings_manager.h"
#include "../../game/logic/game.h"

#include <memory>
#include <optional>
#include <map>

class GameServerPeer{
    SettingsServerPeer settings;
    GameLogicPeer game;
    PacketRouter router;
public:
    GameServerPeer(Peer& peer, GameSettingsManager& settings);
    
    void handle_message(const string& packet);
    void link_game(Game& game);
    void unlink_game();
};

class GameServer{
    Server server;
    map<Peer*, unique_ptr<GameServerPeer>> peers;
    GameSettingsManager settings;
    unique_ptr<Game> game;
        
    void handle_connection(Peer* peer);
    void handle_disconnection(Peer* peer);
    void handle_message(const string& packet, Peer* peer);
    
    void advance();
public:
    GameServer();
    
    void serve(int interval);
};

#endif
