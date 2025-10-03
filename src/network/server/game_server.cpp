#include "game_server.h"

#include "../protocol.h"
#include "../../game/data/default_settings.h"

#include <sstream>

static inline map<unsigned char, unique_ptr<PacketHandler>> create_handlers(SettingsServerPeer& settings, GameLogicPeer& game){
    map<unsigned char, unique_ptr<PacketHandler>> handlers;
    handlers.insert({(unsigned char)MessageType::SETTINGS, settings.create_handler()});
    handlers.insert({(unsigned char)MessageType::GAME, game.create_handler()});
    return handlers;
}

GameServerPeer::GameServerPeer(Peer& peer, GameSettingsManager& settings) :
    settings(peer, settings),
    game(peer),
    router(create_handlers(this->settings, this->game)) {}

void GameServerPeer::handle_message(const string& packet){
    istringstream data(packet);
    router.handle_message(data);
}
void GameServerPeer::link_game(Game& game){
    vector<PlayerInterface*> players;
    for(auto index: settings.get_players()){
        players.push_back(&game.get_player_interface(index));
    }
    this->game.link_game({
        .observers=&game,
        .players=move(players),
    });
}
void GameServerPeer::unlink_game(){
    game.unlink_game();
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

GameServer::GameServer() : settings(DEFAULT_SETTINGS), game(nullptr), server(PORT, (channel_id_t)ChannelId::COUNT) {}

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
        
        advance();
    }
}

void GameServer::advance(){
    if(game != nullptr){
        game->advance();
        if(game->is_over()) {
            for(auto& [id, peer]: peers) peer->unlink_game();
            game = nullptr;
        }
    }
    else if(settings.get_all_starting()){
        settings.start_all();
        game = make_unique<Game>(
            MazeGeneration::EXPAND_TREE,
            settings.get_settings().scores,
            settings.get_settings().allowed_upgrades,
            settings.get_settings().get_teams(),
            settings.get_settings().get_team_num()
        );
        for(auto& [id, peer]: peers) peer->link_game(*game);
    }
}
