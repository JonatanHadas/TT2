#ifndef _GAME_OBJECTS_H
#define _GAME_OBJECTS_H

#include "../../utils/numbers.h"
#include "../../utils/serializer.h"

#include <ostream>
#include <istream>
#include <vector>

using namespace std;

enum class MazeGeneration : unsigned char{
	NONE = 0,
	EXPAND_TREE = 1
};

class Maze{
	vector<vector<bool>> hwalls, vwalls;
public:
	Maze(vector<vector<bool>>&& hwalls, vector<vector<bool>>&& vwalls);
	
	int get_w() const;
	int get_h() const;
	
	bool has_hwall_below(int x, int y) const;
	bool has_vwall_right(int x, int y) const;
	
	void serialize(ostream& output) const;
	static Maze deserialize(istream& input);
};

class KeyState{
public:
	KeyState();
	KeyState(
		bool left,
		bool right,
		bool forward,
		bool back,
		bool shoot
	);

	bool left, right, forward, back, shoot;
	
	void serialize(ostream& output) const;
	static KeyState deserialize(istream& input);

    bool operator==(const KeyState& other) const;
    bool operator!=(const KeyState& other) const;
};

class TankState{
public:
	TankState(
		const Point& position,
		const Point& direction,
		const KeyState& key_state,
		bool active, bool alive
	);

	Point position, direction;
	KeyState key_state;
	bool active, alive;
	
	void serialize(ostream& output) const;
	static TankState deserialize(istream& input);
    
    bool operator==(const TankState& other) const;
    bool operator!=(const TankState& other) const;
};

class Upgrade {
public:
	enum class Type : unsigned char{
		GATLING = 0,
		LASER = 1,
		BOMB = 2,
		RC_MISSILE = 3,
		HOMING_MISSILE = 4,
		MINES = 5,
		DEATH_RAY = 6
	} type;
	int x, y;
	
	Upgrade(int x, int y, Type type);

	void serialize(ostream& output) const;
	static Upgrade deserialize(istream& input);

    bool operator==(const Upgrade& other) const;
    bool operator!=(const Upgrade& other) const;
};

template<>
class Serializer<Upgrade::Type> {
public:
	static void serialize(ostream& output, Upgrade::Type value);
	static Upgrade::Type deserialize(istream& input);
};

class TankUpgradeState{
public:
    TankUpgradeState(
        Upgrade::Type type,
        int state,
        int timer
    );

	Upgrade::Type type;
	int state;
	int timer;

	void serialize(ostream& output) const;
	static TankUpgradeState deserialize(istream& input);

    bool operator==(const TankUpgradeState& other) const;
    bool operator!=(const TankUpgradeState& other) const;
};


class ShotDetails{
public:
	enum class Type : unsigned char{
		ROUND,
		LASER
	};

	ShotDetails(
		const Point& position,
		const Point& velocity,
		Number radius,
		int timer,
		Type type,
		int owner
	);
	
	Point position, velocity;
	Number radius;
	int timer;
	Type type;
	int owner;
	
	void serialize(ostream& output) const;
	static ShotDetails deserialize(istream& input);
};

template<>
class Serializer<ShotDetails::Type> {
public:
	static void serialize(ostream& output, ShotDetails::Type value);
	static ShotDetails::Type deserialize(istream& input);
};


class ShrapnelDetails{
public:
	ShrapnelDetails(
		const Point& start,
		const Point& distance
	);
	
	Point start;
	Point distance;
	
	void serialize(ostream& output) const;
	static ShrapnelDetails deserialize(istream& input);
};

class MissileDetails{
public:
	MissileDetails(
		const Point& position,
		const Point& direction,
		int owner
	);
	
	Point position;
	Point direction;
	int owner;

	void serialize(ostream& output) const;
	static MissileDetails deserialize(istream& input);

    bool operator==(const MissileDetails& other) const;
    bool operator!=(const MissileDetails& other) const;
};


enum class MissileType : unsigned char{
    RC = 0,
    HOMING = 1,
};

template<>
class Serializer<MissileType> {
public:
	static void serialize(ostream& output, MissileType value);
	static MissileType deserialize(istream& input);
};

class MineDetails{
public:
	MineDetails(
		const Point& position,
		const Point& direction,
		int owner
	);
	
	const Point position;
	const Point direction;
	const int owner;
	
	void serialize(ostream& output) const;
	static MineDetails deserialize(istream& input);
};

enum class MineState : unsigned char{
	INACTIVE = 0,
	PRESSED = 1,
	COUNTING = 2,
};

class DeathRayPath{
public:
	DeathRayPath(
		const vector<Point>& path,
		int owner
	);
	
	const vector<Point> path;
	const int owner;
	
	void serialize(ostream& output) const;
	static DeathRayPath deserialize(istream& input);
};

enum class WinCriterion : char{
	BY_SCORE = 0,
	BY_ROUND = 1,
	NEVER = 2,
};

template<>
class Serializer<WinCriterion> {
public:
	static void serialize(ostream& output, WinCriterion value);
	static WinCriterion deserialize(istream& input);
};

enum class ScoringMethod : char{
	LAST_SURVIVOR_END = 0,
	LAST_SURVIVOR = 1,
	TEAM_DEATH = 2,
	PLAYER_DEATH = 3,
};

template<>
class Serializer<ScoringMethod> {
public:
	static void serialize(ostream& output, ScoringMethod value);
	static ScoringMethod deserialize(istream& input);
};

class ScoreSettings{
public:
	ScoringMethod method;
	WinCriterion criterion;
	int tie_break_threshold;
	int amount;
	
	ScoreSettings(
		ScoringMethod method,
		WinCriterion criterion,
		int amount,
		int tie_break_threshold
	);
	
	void serialize(ostream& output) const;
	static ScoreSettings deserialize(istream& input);
};

#endif
