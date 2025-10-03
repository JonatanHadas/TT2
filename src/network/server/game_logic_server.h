#ifndef _GAME_LOGIC_SERVER
#define _GAME_LOGIC_SERVER

#include "../utils/network.h"
#include "../utils/packet_router.h"

#include "../../game/interface/game_observer_hub.h"
#include "../../game/interface/player_interface.h"

#include <memory>
#include <optional>

struct GameInterface{
    GameObserverHub* observers;
    vector<PlayerInterface*> players;
};

class GameLogicPeer : private GameObserver {
    Peer& peer;
    optional<GameInterface> game;
    
    void send(const string& packet);
    void send_unreliable(const string& packet);

    void on_new_round(int round, const Maze& maze, const vector<TankState>& tanks);

    void update_tank(int round, int time, int player, const TankState& state, const optional<TankUpgradeState>& upgrade);
    void update_missile(int round, int time, int missile_id, const MissileDetails& state);
    
    void on_upgrade_added(const Upgrade& upgrade);
    void on_upgrade_taken(const Upgrade& upgrade);
    
    void on_shot_added(int shot_id, int time, const ShotDetails& shot);
    void on_missile_added(int missile_id, int time, const MissileDetails& missile, MissileType type);
    void on_death_ray_added(int death_ray_id, int time, const DeathRayPath& death_ray);
    void on_mine_added(int mine_id, const MineDetails& mine);
    
    void on_explosion(int time, const vector<ShrapnelDetails>& shrapnels);
    
	void on_shot_removed(int shot_id);
	void on_missile_removed(int missile_id);
	void on_death_ray_removed(int death_ray_id);
    void on_mine_removed(int mine_id);
    
    void on_score_changed(const vector<int>& scores);
    void on_game_over();
public:
    GameLogicPeer(Peer& peer);
    ~GameLogicPeer();
    
    GameLogicPeer(GameLogicPeer&&) = delete;
    GameLogicPeer(const GameLogicPeer&) = delete;
    
    GameLogicPeer& operator=(GameLogicPeer&&) = delete;
    GameLogicPeer& operator=(const GameLogicPeer&) = delete;
    
    void link_game(GameInterface&& game);
    void unlink_game();

    unique_ptr<PacketHandler> create_handler();
    PlayerInterface* get_player_interface(int index);
};

#endif
