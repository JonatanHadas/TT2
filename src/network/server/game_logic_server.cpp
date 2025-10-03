#include "game_logic_server.h"
#include "../protocol.h"
#include "../../utils/serialization.h"

#include <sstream>

GameLogicPeer::GameLogicPeer(Peer& peer) : peer(peer), game(nullopt) {}
GameLogicPeer::~GameLogicPeer(){
    unlink_game();
}

void GameLogicPeer::link_game(GameInterface&& game){
    unlink_game();
    this->game = make_optional<GameInterface>(move(game));
    this->game->observers->add_observer(this);
}
void GameLogicPeer::unlink_game(){
    if(game) {
        game->observers->remove_observer(this);
        for(auto player: game->players) player->set_active(false);
    }
    game = nullopt;
}

class PlayerStepHandler : public PacketHandler{
    GameLogicPeer& peer;
public:
    PlayerStepHandler(GameLogicPeer& peer) : peer(peer) {}
    void handle_message(istream& input){
        auto index = deserialize_value<int>(input);
        auto round = deserialize_value<int>(input);
        auto key_state = deserialize_value<KeyState>(input);
        
        auto player = peer.get_player_interface(index);
        if(player != nullptr) player->step(round, key_state);
    }
};

class PlayerActiveHandler : public PacketHandler{
    GameLogicPeer& peer;
public:
    PlayerActiveHandler(GameLogicPeer& peer) : peer(peer) {}
    void handle_message(istream& input){
        auto index = deserialize_value<int>(input);
        auto active = deserialize_value<bool>(input);
        
        auto player = peer.get_player_interface(index);
        if(player != nullptr) player->set_active(active);
    }
};

unique_ptr<PacketHandler> GameLogicPeer::create_handler(){
    map<unsigned char, unique_ptr<PacketHandler>> handlers;
    handlers.insert({(unsigned char)PlayerAction::STEP, make_unique<PlayerStepHandler>(*this)});
    handlers.insert({(unsigned char)PlayerAction::SET_ACTIVE, make_unique<PlayerActiveHandler>(*this)});
    return make_unique<PacketRouter>(move(handlers));
}
PlayerInterface* GameLogicPeer::get_player_interface(int index){
    if(!game) return nullptr;
    if(index < 0 || index > game->players.size()) return nullptr;
    
    return game->players[index];
}

void GameLogicPeer::send(const string& packet){
    peer.send((channel_id_t)ChannelId::MAIN, packet, true);
}

void GameLogicPeer::send_unreliable(const string& packet){
    peer.send((channel_id_t)ChannelId::UNRELIABLE, packet, false);
}

void GameLogicPeer::on_new_round(int round, const Maze& maze, const vector<TankState>& tanks){
    ostringstream packet;
    serialize_value(packet, (unsigned char)MessageType::GAME);
    serialize_value(packet, (unsigned char)GameEvent::ON_NEW_ROUND);
    serialize_value(packet, round);
    serialize_value(packet, maze);
    serialize_value(packet, tanks);

    send(packet.str());
}

void GameLogicPeer::update_tank(int round, int time, int player, const TankState& state, const optional<TankUpgradeState>& upgrade){
    ostringstream packet;
    serialize_value(packet, (unsigned char)MessageType::GAME);
    serialize_value(packet, (unsigned char)GameEvent::UPDATE_TANK);
    serialize_value(packet, round);
    serialize_value(packet, time);
    serialize_value(packet, player);
    serialize_value(packet, state);
    serialize_value(packet, upgrade);

    send_unreliable(packet.str());
}
void GameLogicPeer::update_missile(int round, int time, int missile_id, const MissileDetails& state){
    ostringstream packet;
    serialize_value(packet, (unsigned char)MessageType::GAME);
    serialize_value(packet, (unsigned char)GameEvent::UPDATE_MISSILE);
    serialize_value(packet, round);
    serialize_value(packet, time);
    serialize_value(packet, missile_id);
    serialize_value(packet, state);

    send_unreliable(packet.str());
}

void GameLogicPeer::on_upgrade_added(const Upgrade& upgrade){
    ostringstream packet;
    serialize_value(packet, (unsigned char)MessageType::GAME);
    serialize_value(packet, (unsigned char)GameEvent::ON_UPGRADE_ADDED);
    serialize_value(packet, upgrade);

    send(packet.str());
}
void GameLogicPeer::on_upgrade_taken(const Upgrade& upgrade){
    ostringstream packet;
    serialize_value(packet, (unsigned char)MessageType::GAME);
    serialize_value(packet, (unsigned char)GameEvent::ON_UPGRADE_TAKEN);
    serialize_value(packet, upgrade);

    send(packet.str());
}

void GameLogicPeer::on_shot_added(int shot_id, int time, const ShotDetails& shot){
    ostringstream packet;
    serialize_value(packet, (unsigned char)MessageType::GAME);
    serialize_value(packet, (unsigned char)GameEvent::ON_SHOT_ADDED);
    serialize_value(packet, shot_id);
    serialize_value(packet, time);
    serialize_value(packet, shot);

    send(packet.str());
}
void GameLogicPeer::on_missile_added(int missile_id, int time, const MissileDetails& missile, MissileType type){
    ostringstream packet;
    serialize_value(packet, (unsigned char)MessageType::GAME);
    serialize_value(packet, (unsigned char)GameEvent::ON_MISSILE_ADDED);
    serialize_value(packet, missile_id);
    serialize_value(packet, time);
    serialize_value(packet, missile);
    serialize_value(packet, type);

    send(packet.str());
}
void GameLogicPeer::on_death_ray_added(int death_ray_id, int time, const DeathRayPath& death_ray){
    ostringstream packet;
    serialize_value(packet, (unsigned char)MessageType::GAME);
    serialize_value(packet, (unsigned char)GameEvent::ON_DEATH_RAY_ADDED);
    serialize_value(packet, death_ray_id);
    serialize_value(packet, time);
    serialize_value(packet, death_ray);

    send(packet.str());
}
void GameLogicPeer::on_mine_added(int mine_id, const MineDetails& mine){
    ostringstream packet;
    serialize_value(packet, (unsigned char)MessageType::GAME);
    serialize_value(packet, (unsigned char)GameEvent::ON_MINE_ADDED);
    serialize_value(packet, mine_id);
    serialize_value(packet, mine);

    send(packet.str());
}

void GameLogicPeer::on_explosion(int time, const vector<ShrapnelDetails>& shrapnels){
    ostringstream packet;
    serialize_value(packet, (unsigned char)MessageType::GAME);
    serialize_value(packet, (unsigned char)GameEvent::ON_EXPLOSION);
    serialize_value(packet, time);
    serialize_value(packet, shrapnels);

    send(packet.str());
}

void GameLogicPeer::on_shot_removed(int shot_id){
    ostringstream packet;
    serialize_value(packet, (unsigned char)MessageType::GAME);
    serialize_value(packet, (unsigned char)GameEvent::ON_SHOT_REMOVED);
    serialize_value(packet, shot_id);

    send(packet.str());
}
void GameLogicPeer::on_missile_removed(int missile_id){
    ostringstream packet;
    serialize_value(packet, (unsigned char)MessageType::GAME);
    serialize_value(packet, (unsigned char)GameEvent::ON_MISSILE_REMOVED);
    serialize_value(packet, missile_id);

    send(packet.str());
}
void GameLogicPeer::on_death_ray_removed(int death_ray_id){
    ostringstream packet;
    serialize_value(packet, (unsigned char)MessageType::GAME);
    serialize_value(packet, (unsigned char)GameEvent::ON_DEATH_RAY_REMOVED);
    serialize_value(packet, death_ray_id);

    send(packet.str());
}
void GameLogicPeer::on_mine_removed(int mine_id){
    ostringstream packet;
    serialize_value(packet, (unsigned char)MessageType::GAME);
    serialize_value(packet, (unsigned char)GameEvent::ON_MINE_REMOVED);
    serialize_value(packet, mine_id);

    send(packet.str());
}

void GameLogicPeer::on_score_changed(const vector<int>& scores){
    ostringstream packet;
    serialize_value(packet, (unsigned char)MessageType::GAME);
    serialize_value(packet, (unsigned char)GameEvent::ON_SCORE_CHANGED);
    serialize_value(packet, scores);

    send(packet.str());
}
void GameLogicPeer::on_game_over(){
    ostringstream packet;
    serialize_value(packet, (unsigned char)MessageType::GAME);
    serialize_value(packet, (unsigned char)GameEvent::ON_GAME_OVER);

    send(packet.str());
}
