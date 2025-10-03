#ifndef _GAME_H
#define _GAME_H

#include <memory>
#include <vector>
#include <set>
#include <map>
#include <deque>

#include "maze.h"

#include "../../utils/numbers.h"

#include "../data/game_objects.h"
#include "../interface/game_view.h"
#include "../interface/game_advancer.h"
#include "../interface/player_interface.h"
#include "../interface/game_observer_hub.h"
#include "../interface/game_event_listener_hub.h"

class Game;
class Tank;
class Shot;
class Round;
class WeaponManager;
class RemoteMissileController;

class Game : public GameView, public GameAdvancer, public GameObserverHub, public GameEventListenerHub {
	const MazeGeneration maze_generation;
	const ScoreSettings score_settings;
	const vector<Upgrade::Type> allowed_upgrades;
	unique_ptr<Round> round;
	int round_num;
	int end_timer;
	bool ended;

	vector<int> score;
	const vector<int> teams;
	vector<Tank> tanks;

	void new_round();

    bool is_game_active() const;
	bool can_step() const;
	void step();
	bool check_end();
    
    void update();
    void update_tanks();
    
protected:
    void init_observer(GameObserver* observer);
public:
	Game(
		MazeGeneration maze_generation,
		const ScoreSettings& score_settings,
		const set<Upgrade::Type> allowed_upgrades,
		const vector<int>& teams,
		int team_num
	);
    
	PlayerInterface& get_player_interface(int player);

	int get_round() const;
    int get_time() const;
	const Maze& get_maze() const;
	vector<TankCompleteState> get_states() const;
	vector<ShotPath> get_shots() const;
	vector<MissileState> get_missiles() const;
	vector<const ShrapnelState*> get_shrapnels() const;
	vector<MineCompleteState> get_mines() const;
	vector<DeathRayState> get_death_rays() const;
	const set<unique_ptr<Upgrade>>& get_upgrades() const;
    
    const vector<int>& get_scores() const;
    bool is_over() const;

	void advance();
	void allow_step();

	void kill_tank(int index);
	void upgrade_tank(int index, Upgrade::Type type);
};

class WeaponManager{
public:
	WeaponManager();
	WeaponManager(const WeaponManager&) = delete;
	WeaponManager(WeaponManager&&) = delete;
	WeaponManager& operator=(const WeaponManager&) = delete;
	WeaponManager& operator=(WeaponManager&&) = delete;
	virtual ~WeaponManager();

	virtual bool step(
		const TankState& owner_state,
		const KeyState& previous_keys,
		Round& round
	) = 0;
	virtual void reset() = 0;
};

class ShotManager : public WeaponManager, public GameObserver{
	Game& game;
	const int owner;
	set<int> shots;
public:
	ShotManager(int owner, Game& game);
	~ShotManager();

	bool step(
		const TankState& owner_state,
		const KeyState& previous_keys,
		Round& round
	);
	void reset();

	void on_shot_removed(int shot_id);
};


class AppliedUpgrade : public WeaponManager{
protected:
	TankUpgradeState state;
public:
	AppliedUpgrade(TankUpgradeState state);

	virtual bool allow_moving() const;
	const TankUpgradeState& get_state() const;
	virtual void reset();
};

class GatlingShotManager : public AppliedUpgrade{
	const int owner;
public:
	GatlingShotManager(int owner);
	
	bool step(
		const TankState& owner_state,
		const KeyState& previous_keys,
		Round& round
	);
};

class LaserManager : public AppliedUpgrade{
	const int owner;
public:
	LaserManager(int owner);
	
	bool step(
		const TankState& owner_state,
		const KeyState& previous_keys,
		Round& round
	);
};

class BombManager : public AppliedUpgrade, public GameObserver{
	Game& game;
	Round* round;
	const int owner;
	int shot;
public:
	BombManager(int owner, Game& game);
	~BombManager();
	
	bool step(
		const TankState& owner_state,
		const KeyState& previous_keys,
		Round& round
	);

	void on_shot_removed(int shot_id);
};

class RemoteControlMissileManager : public AppliedUpgrade{
	const int owner;
	int missile;
	RemoteMissileController* controller;
public:
	RemoteControlMissileManager(int owner);
	
	bool step(
		const TankState& owner_state,
		const KeyState& previous_keys,
		Round& round
	);
	
	bool allow_moving() const;
};

class HomingMissileManager : public AppliedUpgrade{
	const int owner;
	int missile;
public:
	HomingMissileManager(int owner);
	
	bool step(
		const TankState& owner_state,
		const KeyState& previous_keys,
		Round& round
	);
};

class MineManager : public AppliedUpgrade{
	const int owner;
	int remaining_mines;
public:
	MineManager(int owner);
	
	bool step(
		const TankState& owner_state,
		const KeyState& previous_keys,
		Round& round
	);
};

class DeathRayManager : public AppliedUpgrade{
	const int owner;
	Game& game;
	int death_ray;

	vector<Point> get_path(const TankState& owner_state);
public:
	DeathRayManager(int owner, Game& game);
	
	bool step(
		const TankState& owner_state,
		const KeyState& previous_keys,
		Round& round
	);
	bool allow_moving() const;
};

class Tank : public PlayerInterface{
	Game& game;
	const int index;

	TankState state;
	unique_ptr<ShotManager> shot_manager;
	unique_ptr<AppliedUpgrade> upgrade;
		
	deque<KeyState> pending_keys;
public:
	Tank(Game& game, int index);

	const TankState& get_state() const;
	const unique_ptr<AppliedUpgrade>& get_upgrade() const;
	void reset(int maze_w, int maze_h);
	void set_upgrade(Upgrade::Type type);

	void step(int round, KeyState key_state);
	void set_active(bool active);

	bool can_advance() const;
	void advance(Round& round);

	void kill();
    
    void update() const;
};

class Projectile{
protected:
	virtual bool step(
		const Maze& maze, const vector<const TankState*>& tanks,
        GameEventListener& event_listener,
		vector<int>& killed_tanks
	) = 0;
public:
	bool advance(Game& game);
};

class Shot : public Projectile{
	ShotDetails state;
	vector<TimePoint> path;
	int ignored_tank;
protected:
	bool step(
		const Maze& maze, const vector<const TankState*>& tanks,
        GameEventListener& event_listener,
		vector<int>& killed_tanks
	);
public:
	Shot(ShotDetails&& details);

	const ShotDetails& get_state() const;
	const vector<TimePoint>& get_path() const;
};

class Shrapnel : public Projectile{
	ShrapnelState state;
protected:
	bool step(
		const Maze& maze, const vector<const TankState*>& tanks,
        GameEventListener& event_listener,
		vector<int>& killed_tanks
	);
public:
	Shrapnel(const ShrapnelDetails& details, const Maze& maze);
	
	const ShrapnelState& get_state() const;
};

class MissileController{
public:
	virtual int get_turn_direction() const = 0;
	virtual int get_target() const = 0;
    virtual MissileType get_type() const = 0;
	virtual bool step(const MissileDetails& missile, const vector<const TankState*>& tanks) = 0;
};

class RemoteMissileController : public MissileController{
	int turn_state;
    int timer;
    bool alive;
public:
	RemoteMissileController();

	int get_turn_direction() const;
	int get_target() const;
    MissileType get_type() const;
	bool step(const MissileDetails& missile, const vector<const TankState*>& tanks);
	
	void steer(int direction);
};

class HomingMissileController : public MissileController{
	int timer;
	int target, turn_state;
	const MazeMap& maze_map;
public:
	HomingMissileController(const MazeMap& maze_map);

	int get_turn_direction() const;
	int get_target() const;
    MissileType get_type() const;
	bool step(const MissileDetails& missile, const vector<const TankState*>& tanks);
};

class Missile : public Projectile{
	MissileDetails state;
	unique_ptr<MissileController> controller;
	bool ignoring_owner;
	int timer;
protected:
	bool step(
		const Maze& maze, const vector<const TankState*>& tanks,
        GameEventListener& event_listener,
		vector<int>& killed_tanks
	);
public:
	Missile(MissileDetails&& details, unique_ptr<MissileController>&& controller);
	
	const MissileDetails& get_state() const;
	const int get_target() const;
    MissileType get_type() const;
};

class Mine{
	const MineDetails details;
	int timer;
	bool started, pressed;
public:
	Mine(MineDetails&& details);
	
	bool step(const vector<TankCompleteState>& tanks, GameEventListener& event_listener);
	
	const MineDetails& get_details() const;
	MineState get_state() const;
};

class DeathRay : public Projectile{
	const DeathRayPath path;
	int timer;
protected:
	bool step(
		const Maze& maze, const vector<const TankState*>& tanks,
        GameEventListener& event_listener,
		vector<int>& killed_tanks
	);
public:
	DeathRay(DeathRayPath&& path);
	
	const DeathRayPath& get_path() const;
	int get_timer() const;
};

class Round{
	Game& game;
    int time;
	const vector<Upgrade::Type>& allowed_upgrades;

	int next_id;
	map<int, unique_ptr<Shot>> shots;
	set<int> removed_shots;
	set<unique_ptr<Shrapnel>> shrapnels;
	map<int, unique_ptr<Missile>> missiles;
	set<int> removed_missiles;
	map<int, unique_ptr<Mine>> mines;
	map<int, unique_ptr<DeathRay>> death_rays;

	set<unique_ptr<Upgrade>> upgrades;
	int upgrade_timer;
	void create_upgrade();

	const Maze maze;
	const MazeMap maze_map;
	
	void remove_mine(int mine_id);
public:
	Round(Game& game, MazeGeneration maze_generation, const vector<Upgrade::Type>& allowed_upgrades);

	const Maze& get_maze() const;
	const MazeMap& get_maze_map() const;

	void step();

	int add_shot(unique_ptr<Shot>&& shot);
	void remove_shot(int shot_id);
	Shot* get_shot(int shot_id) const;

	int add_missile(unique_ptr<Missile>&& missile);
	void remove_missile(int missile_id);
	Missile* get_missile(int missile_id) const;
	
	int add_mine(unique_ptr<Mine>&& mine);
	Mine* get_mine(int mine_id) const;

    void load_death_ray() const;
	int add_death_ray(unique_ptr<DeathRay>&& death_ray);
	void remove_death_ray(int death_ray_id);
	DeathRay* get_death_ray(int death_ray_id) const;

	const map<int, unique_ptr<Shot>>& get_shots() const;
	const map<int, unique_ptr<Missile>>& get_missiles() const;
	const map<int, unique_ptr<Mine>>& get_mines() const;
	const map<int, unique_ptr<DeathRay>>& get_death_rays() const;

	void explode(const Point& source);
	const set<unique_ptr<Shrapnel>>& get_shrapnels() const;
	
	const set<unique_ptr<Upgrade>>& get_upgrades() const;
    
    void update_missiles();
    
    int get_time() const;
};

#endif
