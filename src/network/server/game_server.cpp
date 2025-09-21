#include "game_server.h"

#include "settings_server.h"
#include "../protocol.h"
#include "../../game/data/default_settings.h"

#include <sstream>

static inline map<unsigned char, unique_ptr<PacketHandler>> create_handlers(Peer& peer, GameSettingsManager& settings){
    map<unsigned char, unique_ptr<PacketHandler>> handlers;
    handlers.insert({(unsigned char)MessageType::SETTINGS, make_unique<SettingsServerPeer>(peer, settings)});
    return handlers;
}

GameServerPeer::GameServerPeer(Peer& peer, GameSettingsManager& settings) : router(create_handlers(peer, settings)) {}

void GameServerPeer::handle_message(const string& packet){
    istringstream data(packet);
    router.handle_message(data);
}

void GameServer::handle_connection(Peer* peer){
    peers.insert({
        peer,
        make_unique<GameServerPeer>(*peer, settings)
    });
}

void GameServer::handle_disconnection(Peer* peer){
    peers.erase(peer);
}

void GameServer::handle_message(const string& packet, Peer* peer){
    peers.at(peer)->handle_message(packet);
}

GameServer::GameServer() : settings(DEFAULT_SETTINGS), server(PORT, (channel_id_t)ChannelId::COUNT) {}

void GameServer::serve(int interval){
    while(true){
        auto event = server.get_event(interval);
        
        switch(event.get_type()){
        case EventType::NONE:
            break;
        case EventType::NET_ERROR:
            return;
        case EventType::CONNECT:
            handle_connection(event.get_peer());
            break;
        case EventType::DISCONNECT:
            handle_disconnection(event.get_peer());
            break;
        case EventType::RECEIVE:
            handle_message(event.get_packet(), event.get_peer());
            break;
        }
    }
}
