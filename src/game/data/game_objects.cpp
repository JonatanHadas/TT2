#include "game_objects.h"

#include "../../utils/serialization.h"

Maze::Maze(vector<vector<bool>>&& hwalls, vector<vector<bool>>&& vwalls) :
	hwalls(hwalls),
	vwalls(vwalls) {

}

int Maze::get_w() const {
	return hwalls.size();
}
int Maze::get_h() const{
	return vwalls.at(0).size();
}

bool Maze::has_hwall_below(int x, int y) const{
	if(x < 0 || x >= get_w() || y < 0 || y >= get_h() - 1) return true;
	return hwalls.at(x).at(y);
}
bool Maze::has_vwall_right(int x, int y) const{
	if(x < 0 || x >= get_w() - 1 || y < 0 || y >= get_h()) return true;
	return vwalls.at(x).at(y);
}

void Maze::serialize(ostream& output) const{
	serialize_value(output, hwalls);
	serialize_value(output, vwalls);
}
Maze Maze::deserialize(istream& input) {
	auto hwalls = deserialize_value<vector<vector<bool>>>(input);
	auto vwalls = deserialize_value<vector<vector<bool>>>(input);
	
	return Maze(std::move(hwalls), std::move(vwalls));
}

KeyState::KeyState() : KeyState(false, false, false, false, true) {}
KeyState::KeyState(
	bool left,
	bool right,
	bool forward,
	bool back,
	bool shoot
) : left(left), right(right), forward(forward), back(back), shoot(shoot) {}

void KeyState::serialize(ostream& output) const{
	serialize_flags(output, left, right, forward, back, shoot);
}
KeyState KeyState::deserialize(istream& input){
	auto [left, right, forward, back, shoot] = deserialize_flags<5>(input);
	
	return KeyState(left, right, forward, back, shoot);
}

bool KeyState::operator==(const KeyState& other) const{
    return (
        left == other.left &&
        right == other.right &&
        forward == other.forward &&
        back == other.back &&
        shoot == other.shoot
    );
}
bool KeyState::operator!=(const KeyState& other) const{
    return !((*this) == other);
}

TankState::TankState(
	const Point& position,
	const Point& direction,
	const KeyState& key_state,
	bool active, bool alive
) :
	position(position),
	direction(direction),
	key_state(key_state),
	active(active),
	alive(alive) {
		
}

void TankState::serialize(ostream& output) const{
	serialize_value(output, position);
	serialize_value(output, direction);
	serialize_value(output, key_state);
	serialize_flags(output, active, alive);
}
TankState TankState::deserialize(istream& input){
	auto position = deserialize_value<Point>(input);
	auto direction = deserialize_value<Point>(input);
	auto key_state = deserialize_value<KeyState>(input);
	auto [active, alive] = deserialize_flags<2>(input);
	
	return TankState(
		position,
		direction,
		key_state,
		active, alive
	);
}

bool TankState::operator==(const TankState& other) const{
    return (
        position == other.position &&
        direction == other.direction &&
        key_state == other.key_state &&
        active == other.active &&
        alive == other.alive
    );
}
bool TankState::operator!=(const TankState& other) const{
    return !((*this) == other);
}


Upgrade::Upgrade(int x, int y, Type type) : x(x), y(y), type(type) {}

void Upgrade::serialize(ostream& output) const{
	serialize_value(output, x);
	serialize_value(output, y);
	serialize_value(output, type);
}
Upgrade Upgrade::deserialize(istream& input){
	auto x = deserialize_value<int>(input);
	auto y = deserialize_value<int>(input);
	auto type = deserialize_value<Upgrade::Type>(input);
	
	return Upgrade(x, y, type);
}

bool Upgrade::operator==(const Upgrade& other) const{
    return x == other.x && y == other.y && type == other.type;
}
bool Upgrade::operator!=(const Upgrade& other) const{
    return !((*this) == other);
}


TankUpgradeState::TankUpgradeState(
    Upgrade::Type type,
    int state,
    int timer
) : type(type), state(state), timer(timer) {}

void TankUpgradeState::serialize(ostream& output) const{
    serialize_value(output, type);
    serialize_value(output, state);
    serialize_value(output, timer);
}
TankUpgradeState TankUpgradeState::deserialize(istream& input){
    auto type = deserialize_value<Upgrade::Type>(input);
    auto state = deserialize_value<int>(input);
    auto timer = deserialize_value<int>(input);
    
    return TankUpgradeState(type, state, timer);
}

bool TankUpgradeState::operator==(const TankUpgradeState& other) const{
    return type == other.type && state == other.state && timer == other.timer;
}
bool TankUpgradeState::operator!=(const TankUpgradeState& other) const{
    return !((*this) == other);
}

ShotDetails::ShotDetails(
	const Point& position,
	const Point& velocity,
	Number radius,
	int timer,
	Type type,
	int owner
) :
	position(position),
	velocity(velocity),
	radius(radius),
	timer(timer),
	type(type),
	owner(owner) {
		
}

void ShotDetails::serialize(ostream& output) const {
	serialize_value(output, position);
	serialize_value(output, velocity);
	serialize_value(output, radius);
	serialize_value(output, timer);
	serialize_value(output, owner);
	serialize_value(output, type);
}

ShotDetails ShotDetails::deserialize(istream& input){
	auto position = deserialize_value<Point>(input);
	auto velocity = deserialize_value<Point>(input);
	auto radius = deserialize_value<Number>(input);
	auto timer = deserialize_value<int>(input);
	auto owner = deserialize_value<int>(input);
	auto type = deserialize_value<ShotDetails::Type>(input);
	
	return ShotDetails(
		position, velocity,
		radius,
		timer,
		type,
		owner
	);
}

ShrapnelDetails::ShrapnelDetails(
	const Point& start,
	const Point& distance
) : start(start), distance(distance) {}

void ShrapnelDetails::serialize(ostream& output) const{
	serialize_value(output, start);
	serialize_value(output, distance);
}
ShrapnelDetails ShrapnelDetails::deserialize(istream& input){
	auto start = deserialize_value<Point>(input);
	auto distance = deserialize_value<Point>(input);
	
	return ShrapnelDetails(start, distance);
}

MissileDetails::MissileDetails(
	const Point& position,
	const Point& direction,
	int owner
) :
	position(position),
	direction(direction),
	owner(owner) {
	
}

void MissileDetails::serialize(ostream& output) const{
	serialize_value(output, position);
	serialize_value(output, direction);
	serialize_value(output, owner);
}
MissileDetails MissileDetails::deserialize(istream& input){
	auto position = deserialize_value<Point>(input);
	auto direction = deserialize_value<Point>(input);
	auto owner = deserialize_value<int>(input);
	
	return MissileDetails(
		position,
		direction,
		owner
	);
}

bool MissileDetails::operator==(const MissileDetails& other) const{
    return position == other.position && direction == other.direction && owner == other.owner;
}
bool MissileDetails::operator!=(const MissileDetails& other) const{
    return !(*this == other);
}

MineDetails::MineDetails(
	const Point& position,
	const Point& direction,
	int owner
) : position(position), direction(direction), owner(owner) {}

void MineDetails::serialize(ostream& output) const{
	serialize_value(output, position);
	serialize_value(output, direction);
	serialize_value(output, owner);
}

MineDetails MineDetails::deserialize(istream& input){
	auto position = deserialize_value<Point>(input);
	auto direction = deserialize_value<Point>(input);
	auto owner = deserialize_value<int>(input);
	
	return MineDetails(
		position,
		direction,
		owner
	);
}


DeathRayPath::DeathRayPath(
	const vector<Point>& path,
	int owner
) : path(path), owner(owner) {}

void DeathRayPath::serialize(ostream& output) const{
	serialize_value(output, path);
	serialize_value(output, owner);
}
DeathRayPath DeathRayPath::deserialize(istream& input){
	auto path = deserialize_value<vector<Point>>(input);
	auto owner = deserialize_value<int>(input);
	
	return DeathRayPath(path, owner);
}

ScoreSettings::ScoreSettings(
	ScoringMethod method,
	WinCriterion criterion,
	int amount,
	int tie_break_threshold
) : 
	method(method),
	criterion(criterion),
	amount(amount),
	tie_break_threshold(tie_break_threshold) {
	
}

void ScoreSettings::serialize(ostream& output) const{
	serialize_value(output, (char)method);
	serialize_value(output, (char)criterion);
	serialize_value(output, amount);
	serialize_value(output, tie_break_threshold);
}

ScoreSettings ScoreSettings::deserialize(istream& input){
	auto method = deserialize_value<ScoringMethod>(input);
	auto criterion = deserialize_value<WinCriterion>(input);
	auto amount = deserialize_value<int>(input);
	auto tie_break_threshold = deserialize_value<int>(input);
	
	return ScoreSettings(method, criterion, amount, tie_break_threshold);	
}

void Serializer<Upgrade::Type>::serialize(ostream& output, Upgrade::Type value){
    serialize_value(output, (char)value);
}
Upgrade::Type Serializer<Upgrade::Type>::deserialize(istream& input){
    return (Upgrade::Type)deserialize_value<char>(input);
}

void Serializer<ShotDetails::Type>::serialize(ostream& output, ShotDetails::Type value){
    serialize_value(output, (char)value);
}
ShotDetails::Type Serializer<ShotDetails::Type>::deserialize(istream& input){
    return (ShotDetails::Type)deserialize_value<char>(input);
}

void Serializer<MissileType>::serialize(ostream& output, MissileType value){
    serialize_value(output, (char)value);
}
MissileType Serializer<MissileType>::deserialize(istream& input){
    return (MissileType)deserialize_value<char>(input);
}

void Serializer<ScoringMethod>::serialize(ostream& output, ScoringMethod value){
    serialize_value(output, (char)value);
}
ScoringMethod Serializer<ScoringMethod>::deserialize(istream& input){
    return (ScoringMethod)deserialize_value<char>(input);
}

void Serializer<WinCriterion>::serialize(ostream& output, WinCriterion value){
    serialize_value(output, (char)value);
}
WinCriterion Serializer<WinCriterion>::deserialize(istream& input){
    return (WinCriterion)deserialize_value<char>(input);
}
