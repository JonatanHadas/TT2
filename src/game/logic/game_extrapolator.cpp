#include "game_extrapolator.h"

#include "logic.h"

GameExtrapolator::GameExtrapolator(int team_num, int tank_num) : 
    round_num(-1), ended(false),
    scores(team_num, 0) {

    for(int i = 0; i < tank_num; i++){
        tanks.push_back(TankExtrapolator(*this, i));
    }
}

PlayerInterface& GameExtrapolator::get_player_interface(int player){
    return tanks[player];
}

int GameExtrapolator::get_round() const{
    return round_num;
}
int GameExtrapolator::get_time() const{
    if(round == nullptr) return 0;
    else return round->get_time();
}

const Maze NULL_MAZE({}, {});

const Maze& GameExtrapolator::get_maze() const{
    if(round == nullptr) return NULL_MAZE;
    else return round->get_maze();
}

vector<TankCompleteState> GameExtrapolator::get_states() const{
    vector<TankCompleteState> states;
    for(const auto& tank: tanks){
        states.push_back(tank.get_state().for_view());
    }
    return states;
}
vector<ShotPath> GameExtrapolator::get_shots() const{
    return {};
}
vector<MissileState> GameExtrapolator::get_missiles() const{
    return {};
}
vector<const ShrapnelState*> GameExtrapolator::get_shrapnels() const{
    return {};
}
vector<MineCompleteState> GameExtrapolator::get_mines() const{
    return {};
}
vector<DeathRayState> GameExtrapolator::get_death_rays() const{
    return {};
}

const set<unique_ptr<Upgrade>> NULL_UPGRADES;

const set<unique_ptr<Upgrade>>& GameExtrapolator::get_upgrades() const{
    if(round == nullptr) return NULL_UPGRADES;
    else return round->get_upgrades();
}

const vector<int>& GameExtrapolator::get_scores() const{
    return scores;
}
bool GameExtrapolator::is_over() const{
    return ended;
}

void GameExtrapolator::advance(){
    if(round == nullptr) return;
    
    round->advance();
    for(auto& tank: tanks){
        tank.advance();
    }
}
void GameExtrapolator::allow_step(){
    if(round == nullptr) return;
    
    round->allow_step();
}

void GameExtrapolator::on_new_round(int new_round, const Maze& maze, const vector<TankState>& tank_states){
    round_num = new_round;
    round = make_unique<RoundExtrapolator>(*this, maze);
    for(int i = 0; i < tank_states.size(); i++){
        tanks[i].reset(tank_states[i]);
    }
}

void GameExtrapolator::update_tank(int round, int time, int player, const TankState& state, const optional<TankUpgradeState>& upgrade){
    if(round != round_num) return;
    tanks[player].update(time, {
        .state = state, 
        .upgrade = upgrade
    });
}

void GameExtrapolator::on_upgrade_added(const Upgrade& upgrade){
    if(round == nullptr) return;

    round->add_upgrade(upgrade);
    upgrade_spawned();
}
void GameExtrapolator::on_upgrade_taken(const Upgrade& upgrade){
    if(round == nullptr) return;

    round->remove_upgrade(upgrade);
    upgrade_taken();
}


TankCompleteState TankSnapshot::for_view() const{
    return {
        .state = state,
        .upgrade = upgrade ? &(*upgrade) : nullptr,
    };
}

bool TankSnapshot::operator==(const TankSnapshot& other) const{
    return state == other.state && upgrade == other.upgrade;
}
bool TankSnapshot::operator!=(const TankSnapshot& other) const{
    return !(*this == other);
}


TankExtrapolator::TankExtrapolator(GameExtrapolator& game, int index) :
    game(game),
    index(index),
    playable(false) {}

void TankExtrapolator::step(int round, KeyState key_state){
    if(game.get_round() != round) return;
    next_keys = key_state;
}
void TankExtrapolator::set_active(bool active){
    playable = active;
}

void TankExtrapolator::reset(const TankState& state){
    states.clear();
    states.push_back({
        .state = state,
        .upgrade = nullopt
    });
    time = 0;
}
void TankExtrapolator::update(int update_time, TankSnapshot&& state){
    if((states.empty() || states.back().state.alive) && !state.state.alive){
        if(states.size()) states.back().state.alive = false;
        game.player_died(index);
    }
    
    while(time - states.size() + 1 < update_time){
        if(states.size() == 1) time = update_time;
        else states.pop_front();
    }
    if(time - states.size() + 1 != update_time) return;

    if(states.size() && state == states.front()){
        return;
    }
    
    valid = states.empty();
    states.front() = move(state);
}
const TankSnapshot& TankExtrapolator::get_state() const{
    return states.back();
}

static bool step_tank(TankSnapshot& state, const Maze& maze, Number& friction){
    if(!state.state.alive) return false;
    return advance_tank(state.state, maze, friction);
}

void TankExtrapolator::advance(){
    Number friction = 0;
    if(!valid){
        for(int i = 1; i < states.size(); i++){
            auto state = states[i - 1];
            step_tank(state, game.get_maze(), friction);

            if(playable) state.state.key_state = states[i].state.key_state;
            
            if(state == states[i]) break;
            states[i] = state;
        }
    }
    valid = true;
    
    bool stuck = false;
    while(time < game.get_time()){
        states.push_back(states.back());
        states.back().state.key_state = next_keys;
        stuck = step_tank(states.back(), game.get_maze(), friction);
        time++;
    }
    if(stuck) game.player_stuck(index, friction);

    while(states.size() > 1 && !states.front().state.alive){
        states.pop_front();
    }
}


RoundExtrapolator::RoundExtrapolator(GameExtrapolator& game, const Maze& maze)
    : game(game), time(0), maze(maze) {}
    
void RoundExtrapolator::allow_step(){
    target_time++;
}
void RoundExtrapolator::advance(){
    time = target_time;
}

int RoundExtrapolator::get_time() const{
    return time;
}
const Maze& RoundExtrapolator::get_maze() const{
    return maze;
}

void RoundExtrapolator::add_upgrade(const Upgrade& upgrade){
    upgrades.insert(make_unique<Upgrade>(upgrade));
}
void RoundExtrapolator::remove_upgrade(const Upgrade& upgrade){
    for(const auto& existing: upgrades){
        if(*existing == upgrade) {
            upgrades.erase(existing);
            break;
        }
    }
}
const set<unique_ptr<Upgrade>>& RoundExtrapolator::get_upgrades() const{
    return upgrades;
}
