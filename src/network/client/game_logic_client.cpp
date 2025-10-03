#include "game_logic_client.h"
#include "../protocol.h"
#include "../../utils/serialization.h"

#include <sstream>

GameLogicClient::GameLogicClient(Client& client) : client(client) {}

class OnNewRoundHandler : public PacketHandler{
    GameObserver& observer;
public:
    OnNewRoundHandler(GameObserver& observer) : observer(observer) {}
    void handle_message(istream& input){
        auto round = deserialize_value<int>(input);
        auto maze = deserialize_value<Maze>(input);
        auto tanks = deserialize_value<vector<TankState>>(input);
        observer.on_new_round(round, maze, tanks);
    }
};

class UpdateTankHandler : public PacketHandler{
    GameObserver& observer;
public:
    UpdateTankHandler(GameObserver& observer) : observer(observer) {}
    void handle_message(istream& input){
        auto round = deserialize_value<int>(input);
        auto time = deserialize_value<int>(input);
        auto player = deserialize_value<int>(input);
        auto state = deserialize_value<TankState>(input);
        auto upgrade = deserialize_value<optional<TankUpgradeState>>(input);
        observer.update_tank(round, time, player, state, upgrade);
    }
};
class UpdateMissileHandler : public PacketHandler{
    GameObserver& observer;
public:
    UpdateMissileHandler(GameObserver& observer) : observer(observer) {}
    void handle_message(istream& input){
        auto round = deserialize_value<int>(input);
        auto time = deserialize_value<int>(input);
        auto missile_id = deserialize_value<int>(input);
        auto state = deserialize_value<MissileDetails>(input);
        observer.update_missile(round, time, missile_id, state);
    }
};

class OnUpgradeAddedHandler : public PacketHandler{
    GameObserver& observer;
public:
    OnUpgradeAddedHandler(GameObserver& observer) : observer(observer) {}
    void handle_message(istream& input){
        auto upgrade = deserialize_value<Upgrade>(input);
        observer.on_upgrade_added(upgrade);
    }
};
class OnUpgradeTakenHandler : public PacketHandler{
    GameObserver& observer;
public:
    OnUpgradeTakenHandler(GameObserver& observer) : observer(observer) {}
    void handle_message(istream& input){
        auto upgrade = deserialize_value<Upgrade>(input);
        observer.on_upgrade_taken(upgrade);
    }
};

class OnShotAddedHandler : public PacketHandler{
    GameObserver& observer;
public:
    OnShotAddedHandler(GameObserver& observer) : observer(observer) {}
    void handle_message(istream& input){
        auto shot_id = deserialize_value<int>(input);
        auto time = deserialize_value<int>(input);
        auto shot = deserialize_value<ShotDetails>(input);
        observer.on_shot_added(shot_id, time, shot);
    }
};
class OnMissileAddedHandler : public PacketHandler{
    GameObserver& observer;
public:
    OnMissileAddedHandler(GameObserver& observer) : observer(observer) {}
    void handle_message(istream& input){
        auto missile_id = deserialize_value<int>(input);
        auto time = deserialize_value<int>(input);
        auto missile = deserialize_value<MissileDetails>(input);
        auto type = deserialize_value<MissileType>(input);
        observer.on_missile_added(missile_id, time, missile, type);
    }
};
class OnDeathRayAddedHandler : public PacketHandler{
    GameObserver& observer;
public:
    OnDeathRayAddedHandler(GameObserver& observer) : observer(observer) {}
    void handle_message(istream& input){
        auto death_ray_id = deserialize_value<int>(input);
        auto time = deserialize_value<int>(input);
        auto death_ray = deserialize_value<DeathRayPath>(input);
        observer.on_death_ray_added(death_ray_id, time, death_ray);
    }
};
class OnMineAddedHandler : public PacketHandler{
    GameObserver& observer;
public:
    OnMineAddedHandler(GameObserver& observer) : observer(observer) {}
    void handle_message(istream& input){
        auto mine_id = deserialize_value<int>(input);
        auto mine = deserialize_value<MineDetails>(input);
        observer.on_mine_added(mine_id, mine);
    }
};

class OnExplosionHandler : public PacketHandler{
    GameObserver& observer;
public:
    OnExplosionHandler(GameObserver& observer) : observer(observer) {}
    void handle_message(istream& input){
        auto time = deserialize_value<int>(input);
        auto shrapnels = deserialize_value<vector<ShrapnelDetails>>(input);
        observer.on_explosion(time, shrapnels);
    }
};

class OnShotRemovedHandler : public PacketHandler{
    GameObserver& observer;
public:
    OnShotRemovedHandler(GameObserver& observer) : observer(observer) {}
    void handle_message(istream& input){
        auto shot_id = deserialize_value<int>(input);
        observer.on_shot_removed(shot_id);
    }
};
class OnMissileRemovedHandler : public PacketHandler{
    GameObserver& observer;
public:
    OnMissileRemovedHandler(GameObserver& observer) : observer(observer) {}
    void handle_message(istream& input){
        auto missile_id = deserialize_value<int>(input);
        observer.on_missile_removed(missile_id);
    }
};
class OnDeathRayRemovedHandler : public PacketHandler{
    GameObserver& observer;
public:
    OnDeathRayRemovedHandler(GameObserver& observer) : observer(observer) {}
    void handle_message(istream& input){
        auto death_ray_id = deserialize_value<int>(input);
        observer.on_death_ray_removed(death_ray_id);
    }
};
class OnMineRemovedHandler : public PacketHandler{
    GameObserver& observer;
public:
    OnMineRemovedHandler(GameObserver& observer) : observer(observer) {}
    void handle_message(istream& input){
        auto mine_id = deserialize_value<int>(input);
        observer.on_mine_removed(mine_id);
    }
};

class OnScoreChangedHandler : public PacketHandler{
    GameObserver& observer;
public:
    OnScoreChangedHandler(GameObserver& observer) : observer(observer) {}
    void handle_message(istream& input){
        auto scores = deserialize_value<vector<int>>(input);
        observer.on_score_changed(scores);
    }
};
class OnGameOverHandler : public PacketHandler{
    GameObserver& observer;
public:
    OnGameOverHandler(GameObserver& observer) : observer(observer) {}
    void handle_message(istream& input){
        observer.on_game_over();
    }
};

GameObserver& GameLogicClient::as_observer(){
    return *this;
}

unique_ptr<PacketHandler> GameLogicClient::create_handler(){
    map<unsigned char, unique_ptr<PacketHandler>> handlers;
    handlers.insert({(unsigned char)GameEvent::ON_NEW_ROUND, make_unique<OnNewRoundHandler>(as_observer())});
    handlers.insert({(unsigned char)GameEvent::UPDATE_TANK, make_unique<UpdateTankHandler>(as_observer())});
    handlers.insert({(unsigned char)GameEvent::UPDATE_MISSILE, make_unique<UpdateMissileHandler>(as_observer())});
    handlers.insert({(unsigned char)GameEvent::ON_UPGRADE_ADDED, make_unique<OnUpgradeAddedHandler>(as_observer())});
    handlers.insert({(unsigned char)GameEvent::ON_UPGRADE_TAKEN, make_unique<OnUpgradeTakenHandler>(as_observer())});
    handlers.insert({(unsigned char)GameEvent::ON_SHOT_ADDED, make_unique<OnShotAddedHandler>(as_observer())});
    handlers.insert({(unsigned char)GameEvent::ON_MISSILE_ADDED, make_unique<OnMissileAddedHandler>(as_observer())});
    handlers.insert({(unsigned char)GameEvent::ON_DEATH_RAY_ADDED, make_unique<OnDeathRayAddedHandler>(as_observer())});
    handlers.insert({(unsigned char)GameEvent::ON_MINE_ADDED, make_unique<OnMineAddedHandler>(as_observer())});
    handlers.insert({(unsigned char)GameEvent::ON_EXPLOSION, make_unique<OnExplosionHandler>(as_observer())});
	handlers.insert({(unsigned char)GameEvent::ON_SHOT_REMOVED, make_unique<OnShotRemovedHandler>(as_observer())});
	handlers.insert({(unsigned char)GameEvent::ON_MISSILE_REMOVED, make_unique<OnMissileRemovedHandler>(as_observer())});
	handlers.insert({(unsigned char)GameEvent::ON_DEATH_RAY_REMOVED, make_unique<OnDeathRayRemovedHandler>(as_observer())});
    handlers.insert({(unsigned char)GameEvent::ON_MINE_REMOVED, make_unique<OnMineRemovedHandler>(as_observer())});
    handlers.insert({(unsigned char)GameEvent::ON_SCORE_CHANGED, make_unique<OnScoreChangedHandler>(as_observer())});
    handlers.insert({(unsigned char)GameEvent::ON_GAME_OVER, make_unique<OnGameOverHandler>(as_observer())});
    return make_unique<PacketRouter>(move(handlers));
}

void GameLogicClient::init_observer(GameObserver* observer) {}

class RemotePlayerInterface : public PlayerInterface{
    Client& client;
    const int index;
    PlayerInterface* const aggregate;
    
    void send(const string& packet){
        client.send((channel_id_t)ChannelId::MAIN, packet, true);
    }
public:
    RemotePlayerInterface(Client& client, int index, PlayerInterface* aggregate) : client(client), index(index), aggregate(aggregate) {}
    
	void step(int round, KeyState key_state){
	    ostringstream packet;
	    serialize_value(packet, (unsigned char)MessageType::GAME);
	    serialize_value(packet, (unsigned char)PlayerAction::STEP);
        serialize_value(packet, index);
	    serialize_value(packet, round);
	    serialize_value(packet, key_state);

	    send(packet.str());
	    if(aggregate != nullptr) aggregate->step(round, key_state);
	}
	void set_active(bool active){
	    ostringstream packet;
	    serialize_value(packet, (unsigned char)MessageType::GAME);
	    serialize_value(packet, (unsigned char)PlayerAction::SET_ACTIVE);
        serialize_value(packet, index);
	    serialize_value(packet, active);

	    send(packet.str());
	    if(aggregate != nullptr) aggregate->set_active(active);
	}
};

vector<unique_ptr<PlayerInterface>> GameLogicClient::link_game(GameObserver& observer, vector<PlayerInterface*> players){
    add_observer(&observer);
    
    vector<unique_ptr<PlayerInterface>> interfaces;
    for(int i = 0; i < players.size(); i++){
        interfaces.push_back(make_unique<RemotePlayerInterface>(client, i, players[i]));
    }
    return interfaces;
}
void GameLogicClient::unlink_game(GameObserver& observer){
    remove_observer(&observer);
}
