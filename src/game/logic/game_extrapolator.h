#ifndef _GAME_EXTRAPOLATOR_H
#define _GAME_EXTRAPOLATOR_H

#include <deque>
#include <map>
#include <functional>

using namespace std;

#include "../interface/game_observer.h"
#include "../interface/game_view.h"
#include "../interface/game_advancer.h"
#include "../interface/game_event_listener_hub.h"
#include "../interface/player_interface.h"

#include "../logic/maze.h"

class TankExtrapolator;
class RoundExtrapolator;
class GameExtrapolator;

struct TimedState{
    int time;
    const TankState* state;
};

class OldTankStateSaver{
    GameExtrapolator& game;
    vector<deque<TankState>> old_tank_states;
    int time;
public:
    OldTankStateSaver(GameExtrapolator& game, int time);

    vector<const TankState*> get_old_tank_states(int at_time) const;
    void save_old_tank_state(int at_time, int index, const TankState& tank);
    void discard_until_time(int new_time);
};


class GameExtrapolator : public GameObserver, public GameView, public GameAdvancer, public GameEventListenerHub {
    int round_num;
    bool ended;
    
    unique_ptr<RoundExtrapolator> round;
    vector<int> scores;
    vector<TankExtrapolator> tanks;
public:
    GameExtrapolator(int team_num, int tank_num);

	PlayerInterface& get_player_interface(int player);
    
    vector<const TankState*> get_old_states(int time) const;
    vector<TimedState> get_oldest_states() const;

    // View
	int get_round() const;
    int get_time() const;
	const Maze& get_maze() const;
	const MazeMap& get_maze_map() const;

	vector<TankCompleteState> get_states() const;
	vector<ShotPath> get_shots() const;
	vector<MissileState> get_missiles() const;
	vector<const ShrapnelState*> get_shrapnels() const;
	vector<MineCompleteState> get_mines() const;
	vector<DeathRayState> get_death_rays() const;
	const set<unique_ptr<Upgrade>>& get_upgrades() const;
    
    const vector<int>& get_scores() const;
    bool is_over() const;
    
    // Advancer
    void advance();
    void allow_step();
    
    // Observer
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

    void save_old_tank_state(int time, int index, const TankState& state);
};

struct TankSnapshot{
    TankState state;
    optional<TankUpgradeState> upgrade;
    
    TankCompleteState for_view() const;
    
    bool operator==(const TankSnapshot& other) const;
    bool operator!=(const TankSnapshot& other) const;
};

class TankExtrapolator : public PlayerInterface {
    const int index;
    bool playable;
    GameExtrapolator& game;
    
    int time;
    bool valid;
    deque<TankSnapshot> states;
    KeyState next_keys;
public:
    TankExtrapolator(GameExtrapolator& game, int index);
    
    void step(int round, KeyState key_state);
    void set_active(bool active);
    
    void reset(const TankState& state);
    void update(int update_time, TankSnapshot&& state);
    const TankSnapshot& get_state() const;
    const TankState* get_old_state(int at_time) const;
    int get_last_update_time() const;
    
    void advance();
};

class ShotExtrapolator{
    int time;
    ShotDetails state;
    vector<TimePoint> path;
public:
    ShotExtrapolator(int time, const ShotDetails& state);
    
    bool advance(int target_time, const Maze& maze, GameEventListener& event_listener);

    const ShotDetails& get_state() const;
    const vector<TimePoint>& get_path() const;
};

class ShrapnelExtrapolator{
    ShrapnelState state;
    const int start_time;
public:
    ShrapnelExtrapolator(int time, const ShrapnelDetails& details, const Maze& maze);
    
    bool advance(int target_time);
    const ShrapnelState& get_state() const;
};

struct MissileControl{
    int target = -1;
    int turn_direction = 0;
    
    bool operator==(const MissileControl& other) const;
    bool operator!=(const MissileControl& other) const;
};

struct MissileControlResult{
    MissileControl control;
    int timer;
};

typedef function<MissileControlResult(
    int,
    const MissileDetails&,
    const vector<const TankState*>&,
    const MazeMap&
)> MissileExtrapolatorController;

struct MissileExtrapolatorState{
    MissileDetails state;
    MissileControl control;
};

class MissileExtrapolator : public OldTankStateSaver{
    GameExtrapolator& game;
    
    int target;
    deque<MissileExtrapolatorState> states;
    bool valid;
    int start_time, time, last_valid, timer;

    const MissileExtrapolatorController& controller;
public:
    MissileExtrapolator(
        int time, const MissileDetails& state,
        MissileType type,
        GameExtrapolator& game
    );

    int get_target() const;
    const MissileDetails& get_state() const;
    
    void update(int time, const MissileDetails& state);
    bool advance(int target_time);
};

class MineExtrapolator{
    const MineDetails details;
    int timer;
public:
    MineExtrapolator(const MineDetails& details);
    
    void check(const vector<TankCompleteState>& tanks, GameEventListener& event_listener);
    const MineDetails& get_details() const;
    MineState get_state() const;
};

struct DeathRayData{
    DeathRayPath path;
    int start_time;
};

class RoundExtrapolator{
    const Maze maze;
    const MazeMap maze_map;
    GameExtrapolator& game;
    int target_time;
    int time;
    
    set<unique_ptr<Upgrade>> upgrades;    

    map<int, unique_ptr<ShotExtrapolator>> shots;
    set<int> removed_shots;
    set<unique_ptr<ShrapnelExtrapolator>> shrapnels;
    map<int, unique_ptr<MissileExtrapolator>> missiles;
    set<int> removed_missiles;
    map<int, unique_ptr<MineExtrapolator>> mines;
    map<int, const unique_ptr<DeathRayData>> death_rays;
    set<OldTankStateSaver*> old_tank_state_savers;
public:
    RoundExtrapolator(GameExtrapolator& game, const Maze& maze);
    
    void allow_step();
    void advance();
    int get_time() const;
    const Maze& get_maze() const;
    const MazeMap& get_maze_map() const;
    
    void add_upgrade(const Upgrade& upgrade);
    void remove_upgrade(const Upgrade& upgrade);
    const set<unique_ptr<Upgrade>>& get_upgrades() const;
    
    void add_shot(int id, unique_ptr<ShotExtrapolator>&& shot);
    void remove_shot(int id);
    const map<int, unique_ptr<ShotExtrapolator>>& get_shots() const;

    void add_shrapnel(unique_ptr<ShrapnelExtrapolator>&& shrapnel);
	const set<unique_ptr<ShrapnelExtrapolator>>& get_shrapnels() const;

	void add_missile(int id, unique_ptr<MissileExtrapolator>&& missile);
    void remove_missile(int id);
	const map<int, unique_ptr<MissileExtrapolator>>& get_missiles() const;
    MissileExtrapolator* get_missile(int id) const;

	void add_mine(int id, unique_ptr<MineExtrapolator>&& mine);
    void remove_mine(int id);
	const map<int, unique_ptr<MineExtrapolator>>& get_mines() const;

	void add_death_ray(int id, unique_ptr<DeathRayData>&& death_ray);
    void remove_death_ray(int id);
    const map<int, const unique_ptr<DeathRayData>>& get_death_rays() const;
    
    void save_old_tank_state(int time, int index, const TankState& state);
};

#endif
