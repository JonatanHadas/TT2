#include "game_extrapolator.h"

#include "geometry.h"
#include "logic.h"

OldTankStateSaver::OldTankStateSaver(GameExtrapolator& game, int time) : game(game), time(time) {
    for(const auto& tank: game.get_oldest_states()){
        old_tank_states.push_back(deque<TankState>(max(tank.time - time, 0), *tank.state));
    }
}

vector<const TankState*> OldTankStateSaver::get_old_tank_states(int at_time) const{
    auto states = game.get_old_states(at_time);
    for(int i = 0; i < states.size(); i++){
        if(states[i] != nullptr) continue;
        states[i] = &old_tank_states[i][at_time - time];
    }
    return states;
}
void OldTankStateSaver::save_old_tank_state(int at_time, int index, const TankState& tank){
    while(time + old_tank_states[index].size() <= at_time){
        old_tank_states[index].push_back(tank);
    }
}
void OldTankStateSaver::discard_until_time(int new_time){
    while(time < new_time){
        time++;
        for(auto& queue: old_tank_states){
            if(queue.size()) queue.pop_front();
        }
    }
}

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

const Maze NULL_MAZE({{}}, {{}});
const MazeMap NULL_MAZE_MAP(NULL_MAZE);

const Maze& GameExtrapolator::get_maze() const{
    if(round == nullptr) return NULL_MAZE;
    else return round->get_maze();
}
const MazeMap& GameExtrapolator::get_maze_map() const{
    if(round == nullptr) return NULL_MAZE_MAP;
    else return round->get_maze_map();
}

vector<const TankState*> GameExtrapolator::get_old_states(int time) const{
    vector<const TankState*> states;
    for(const auto& tank: tanks){
        states.push_back(tank.get_old_state(time));
    }
    return states;
}
vector<TimedState> GameExtrapolator::get_oldest_states() const{
    vector<TimedState> states;
    for(const auto& tank: tanks){
        int time = tank.get_last_update_time();
        states.push_back({
            .time = time,
            .state = tank.get_old_state(time)
        });
    }
    return states;
}


void GameExtrapolator::save_old_tank_state(int time, int index, const TankState& state){
    if(round == nullptr) return;
    round->save_old_tank_state(time, index, state);
}

vector<TankCompleteState> GameExtrapolator::get_states() const{
    vector<TankCompleteState> states;
    for(const auto& tank: tanks){
        states.push_back(tank.get_state().for_view());
    }
    return states;
}
vector<ShotPath> GameExtrapolator::get_shots() const{
	vector<ShotPath> shots;
    if(round != nullptr){
        for(const auto& [id, shot]: round->get_shots()){
            shots.push_back({
                .id=id,
                .state=shot->get_state(),
                .path=shot->get_path()
            });
        }
    }

	return shots;
}
vector<MissileState> GameExtrapolator::get_missiles() const{
	vector<MissileState> missiles;
    if(round != nullptr){
        for(const auto& [id, missile]: round->get_missiles()){
            missiles.push_back({
                .state=missile->get_state(),
                .target=missile->get_target()
            });
        }
    }

	return missiles;
}
vector<const ShrapnelState*> GameExtrapolator::get_shrapnels() const{
	vector<const ShrapnelState*> shrapnels;
    if(round != nullptr){
        for(const auto& shrapnel: round->get_shrapnels()){
            shrapnels.push_back(&shrapnel->get_state());
        }
    }
	return shrapnels;
}
vector<MineCompleteState> GameExtrapolator::get_mines() const{
	vector<MineCompleteState> mines;
    if(round != nullptr){
        for(const auto& entry: round->get_mines()){
            mines.push_back({
                .details=entry.second->get_details(),
                .state=entry.second->get_state()
            });
        }
    }
	return mines;
}
vector<DeathRayState> GameExtrapolator::get_death_rays() const{
	vector<DeathRayState> death_rays;
    if(round != nullptr){
        for(const auto& [id, death_ray]: round->get_death_rays()){
            death_rays.push_back({
                .path = death_ray->path,
                .timer = get_time() - death_ray->start_time,
            });
        }
    }
	return death_rays;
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
void GameExtrapolator::update_missile(int round, int time, int missile_id, const MissileDetails& state){
    if(round != round_num) return;
    auto missile = this->round->get_missile(missile_id);
    if(missile != nullptr) missile->update(time, state);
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

void GameExtrapolator::on_shot_added(int shot_id, int time, const ShotDetails& shot){
    round->add_shot(shot_id, make_unique<ShotExtrapolator>(time, shot));
}
void GameExtrapolator::on_missile_added(int missile_id, int time, const MissileDetails& missile, MissileType type){
    round->add_missile(missile_id, make_unique<MissileExtrapolator>(
        time, missile,
        type,
        *this
    ));
}
void GameExtrapolator::on_death_ray_added(int death_ray_id, int time, const DeathRayPath& death_ray){
    round->add_death_ray(death_ray_id, make_unique<DeathRayData>(DeathRayData({
        .path = death_ray,
        .start_time = time
    })));
    death_ray_fired();
}
void GameExtrapolator::on_mine_added(int mine_id, const MineDetails& mine){
    round->add_mine(mine_id, make_unique<MineExtrapolator>(mine));
    mine_placed(mine);
}


void GameExtrapolator::on_explosion(int time, const vector<ShrapnelDetails>& shrapnels){
    for(const auto& shrapnel: shrapnels){
        round->add_shrapnel(make_unique<ShrapnelExtrapolator>(time, shrapnel, get_maze()));
    }
    explosion();
}

void GameExtrapolator::on_shot_removed(int shot_id){
    round->remove_shot(shot_id);
}
void GameExtrapolator::on_missile_removed(int missile_id){
    round->remove_missile(missile_id);
}
void GameExtrapolator::on_death_ray_removed(int death_ray_id){
    round->remove_death_ray(death_ray_id);
}
void GameExtrapolator::on_mine_removed(int mine_id){
    round->remove_mine(mine_id);
}

void GameExtrapolator::on_score_changed(const vector<int>& scores){
    this->scores = scores;
}
void GameExtrapolator::on_game_over(){
    ended = true;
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

    while(get_last_update_time() < update_time){
        if(states.size() == 1) time = update_time;
        else {
            game.save_old_tank_state(get_last_update_time(), index, states.front().state);
            states.pop_front();
        }
    }
    if(get_last_update_time() != update_time) return;

    if(states.size() && state == states.front()){
        return;
    }

    valid = states.empty();
    if(
        state.upgrade && state.upgrade->type == Upgrade::Type::DEATH_RAY && state.upgrade->state == 1 && 
        (
            !states.front().upgrade ||
            states.front().upgrade->type != Upgrade::Type::DEATH_RAY ||
            states.front().upgrade->state != 1
        )
    ){
        game.death_ray_loading();
    }

    states.front() = move(state);
}
const TankSnapshot& TankExtrapolator::get_state() const{
    return states.back();
}
const TankState* TankExtrapolator::get_old_state(int at_time) const{
    int index = at_time + 1 + states.size() - time;
    if(index < 0) return nullptr;
    if(index >= states.size()) return &states.back().state;
    return &states[index].state;
}
int TankExtrapolator::get_last_update_time() const{
    return time - states.size() + 1;
}

static void step_tank(TankSnapshot& state, GameExtrapolator& game, const KeyState& prev_keys, int index){
    if(!state.state.alive) return;
    if(state.upgrade){
        switch(state.upgrade->type){
		case Upgrade::Type::GATLING:
            if(state.upgrade->state) {
                state.upgrade->timer++;
                if(!state.state.key_state.shoot) state.upgrade = nullopt;
            }
            else{
                if(state.state.key_state.shoot && !prev_keys.shoot) state.upgrade->state = 1;
            }
            break;
		case Upgrade::Type::LASER:
            if(state.state.key_state.shoot && !prev_keys.shoot) state.upgrade = nullopt;
            break;
		case Upgrade::Type::BOMB:
            if(state.state.key_state.shoot && !prev_keys.shoot){
                if(state.upgrade->state) state.upgrade = nullopt;
                else state.upgrade->state = 1;
            }
            break;
		case Upgrade::Type::HOMING_MISSILE:
            if(state.state.key_state.shoot && !prev_keys.shoot && !state.upgrade->state)
                state.upgrade->state = 1;
            break;
		case Upgrade::Type::MINES:
            break;
		case Upgrade::Type::RC_MISSILE:
            if(state.upgrade->state) return;
            else if(state.state.key_state.shoot && !prev_keys.shoot) state.upgrade->state = 1;
            break;
		case Upgrade::Type::DEATH_RAY:
            if(state.upgrade->timer > 0){
                state.upgrade->timer--;
                if(state.upgrade->state) return;
            }
            else{
                switch(state.upgrade->state){
                case 0:
                    if(state.state.key_state.shoot && !prev_keys.shoot){
                        state.upgrade->state = 1;
                        state.upgrade->timer = DEATH_RAY_LOAD_TIME;
                        if(index >= 0) game.death_ray_loading();
                    }
                    break;
                case 1:
                    state.upgrade->state = 2;
                    return;
                case 2:
                    if(--state.upgrade->timer <= -DEATH_RAY_TTL) state.upgrade = nullopt;
                    return;
                }
            }
            break;
        }
    }
    Number friction = 0;
    if(advance_tank(state.state, game.get_maze(), friction) && index >= 0){
        game.player_stuck(index, friction);
    };
}

void TankExtrapolator::advance(){
    if(!valid){
        for(int i = 1; i < states.size(); i++){
            auto state = states[i - 1];

            if(playable) state.state.key_state = states[i].state.key_state;
            step_tank(state, game, states[i - 1].state.key_state, -1);


            if(state == states[i]) break;
            states[i] = state;
        }
    }
    valid = true;

    while(time < game.get_time()){
        time++;
        states.push_back(states.back());

        auto prev_keys = states.back().state.key_state;
        states.back().state.key_state = next_keys;
        step_tank(states.back(), game, prev_keys, time < game.get_time() ? -1 : index);
    }

    while(states.size() > 1 && !states.front().state.alive){
        states.pop_front();
    }
}


ShotExtrapolator::ShotExtrapolator(int time, const ShotDetails& state) : time(time), state(state) {}

bool ShotExtrapolator::advance(int target_time, const Maze& maze, GameEventListener& event_listener){
    path.clear();

    bool deflected = false;
    int tank = -1;
    while(time < target_time && state.timer != 0){
        time++;
        int prev_size = path.size();
        advance_shot(state, maze, {}, tank, path);
        if(path.size() - prev_size > 1) deflected = true;

        if(state.timer > 0) state.timer--;
    }
    if(deflected) event_listener.shot_deflected(state.type);

    return state.timer == 0;
}

const ShotDetails& ShotExtrapolator::get_state() const{
    return state;
}
const vector<TimePoint>& ShotExtrapolator::get_path() const{
    return path;
}

ShrapnelExtrapolator::ShrapnelExtrapolator(int time, const ShrapnelDetails& details, const Maze& maze) :
    start_time(time), state({
        .details = details,
        .collision =  get_shrapnel_wall_collision(details, maze),
		.timer = 0
    }) {}

bool ShrapnelExtrapolator::advance(int target_time){
    state.timer = target_time - start_time;
    return state.timer > SHRAPNEL_TTL;
}
const ShrapnelState& ShrapnelExtrapolator::get_state() const{
    return state;
}


static MissileControlResult control_rc_missile(
    int timer, const MissileDetails& missile,
    const vector<const TankState*>& tanks, const MazeMap& maze_map
){
    const auto& tank = *tanks[missile.owner];
    return {
        .control = {
            .target = -1,
            .turn_direction = tank.alive ? (
                (tank.key_state.right ? 1 : 0) - (tank.key_state.left ? 1 : 0)
            ) : 0
        },
        .timer = tank.alive ? BROADCAST_INTERVAL : -1
    };
}

static MissileControlResult control_homing_missile(
    int timer, const MissileDetails& missile,
    const vector<const TankState*>& tanks, const MazeMap& maze_map
){
    int target = -1;
    int turn_direction = 0;
    int timer_length = -1;

    if(timer > HOMING_TIME){
        turn_direction = target_missile_turn(maze_map, missile, tanks, target);
        if(target != -1){
            int distance = maze_map.get_direction(
                missile.position.x, missile.position.y,
                tanks[target]->position.x, tanks[target]->position.y
            ).distance;
            timer_length = min(MIN_HOMING_TIME + distance * HOMING_TIME_STEP, MAX_HOMING_TIME);            
        }
    }

    return {
        .control = {
            .target = target,
            .turn_direction = turn_direction
        },
        .timer = timer_length
    };
}

bool MissileControl::operator==(const MissileControl& other) const{
    return target == other.target && turn_direction == other.turn_direction;
}
bool MissileControl::operator!=(const MissileControl& other) const{
    return !(*this == other);
}

static const map<MissileType, MissileExtrapolatorController> MISSILE_CONTROLLERS({
    {MissileType::RC, control_rc_missile},
    {MissileType::HOMING, control_homing_missile}
});

MissileExtrapolator::MissileExtrapolator(
    int time, const MissileDetails& state,
    MissileType type,
    GameExtrapolator& game
) : OldTankStateSaver(game, time),
    game(game),
    start_time(time), time(time), last_valid(time-1), valid(true), timer(0),
    controller(MISSILE_CONTROLLERS.at(type)),
    states(1, {
        .state = state,
    }) {}

int MissileExtrapolator::get_target() const{
    return states.back().control.target;
}
const MissileDetails& MissileExtrapolator::get_state() const{
    return states.back().state;
}

void MissileExtrapolator::update(int update_time, const MissileDetails& state){
    while(time - states.size() + 1 < update_time){
        if(states.size() == 1) time = update_time;
        else states.pop_front();
    }
    if(time - states.size() + 1 != update_time) return;
    discard_until_time(update_time - 1);

    if(states.size() && state == states.front().state){
        return;
    }

    valid = states.empty();

    states.front() = {
        .state = state,
    };
    last_valid = update_time - 1;
}

bool MissileExtrapolator::advance(int target_time){
    for(;last_valid < time - 1; last_valid++){
        auto& state = states[last_valid + states.size() - time];
        auto& next_state = states[last_valid + states.size() - time + 1];
        auto new_control = controller(
            last_valid + 1 - start_time,
            state.state,
            get_old_tank_states(last_valid + 1),
            game.get_maze_map()
        );
        
        if(new_control.control != next_state.control) valid = false;
        next_state.control = new_control.control;
        
        if(!valid && last_valid < time - 1){
            auto new_state = state.state;
            advance_missile(new_state, next_state.control.turn_direction, game.get_maze());

            if(new_state == next_state.state) valid = true;
            else next_state.state = new_state;
        }        
    }
    valid = true;

    while(time < game.get_time()){
        time++;
        last_valid++;
        timer++;
        
        states.push_back(states.back());
        auto new_control = controller(
            time - start_time,
            states.back().state,
            get_old_tank_states(time),
            game.get_maze_map()
        );
        
        states.back().control = new_control.control;
        if(advance_missile(states.back().state, states.back().control.turn_direction, game.get_maze())){
            game.missile_deflected();
        };
        if(timer >= new_control.timer){
            timer = 0;
            if(new_control.timer >= 0){
                game.missile_timer(states.back().state, new_control.control.target);
            }
        }            
    }

    return time - start_time > MISSILE_TTL;
}


MineExtrapolator::MineExtrapolator(const MineDetails& details) : details(details), timer(0) {}

void MineExtrapolator::check(const vector<TankCompleteState>& tanks, GameEventListener& event_listener){
    bool previously_pressed = (timer == MINE_TIME);
    if(timer > 0) timer--;

	for(const auto tank: tanks){
		if(check_mine_collision(details, tank.state)){
			timer = MINE_TIME;
		}
	}
    if(!previously_pressed && timer == MINE_TIME) event_listener.mine_activated();


}
const MineDetails& MineExtrapolator::get_details() const{
    return details;
}
MineState MineExtrapolator::get_state() const{
    if(timer == 0) return MineState::INACTIVE;
    if(timer == MINE_TIME) return MineState::PRESSED;
    return MineState::COUNTING;
}


RoundExtrapolator::RoundExtrapolator(GameExtrapolator& game, const Maze& maze)
    : game(game), time(0), target_time(0), maze(maze), maze_map(maze) {}

void RoundExtrapolator::allow_step(){
    target_time++;
}
void RoundExtrapolator::advance(){
    time = target_time;

    for(int id: removed_shots){
        remove_shot(id);
    }
    for(auto& [id, shot]: shots){
        if(shot->advance(time, maze, game)) removed_shots.insert(id);
    }

	vector<const unique_ptr<ShrapnelExtrapolator>*> removed_shrapnel;
	for(const auto& shrapnel: shrapnels){
		if(shrapnel->advance(time)) removed_shrapnel.push_back(&shrapnel);
	}
	for(auto shrapnel: removed_shrapnel){
		shrapnels.erase(*shrapnel);
	}

    for(int id: removed_missiles){
        remove_missile(id);
    }
    for(auto& [id, missile]: missiles){
        if(missile->advance(time)) removed_missiles.insert(id);
    }

    for(const auto& [id, mine]: mines){
        mine->check(game.get_states(), game);
    }

	vector<int> removed_death_rays;
	for(const auto& [id, death_ray]: death_rays){
		if(death_ray->start_time + DEATH_RAY_TTL <= time){
			removed_death_rays.push_back(id);
		}
	}
	for(int death_ray_id: removed_death_rays){
		remove_death_ray(death_ray_id);
	}
}

int RoundExtrapolator::get_time() const{
    return time;
}
const Maze& RoundExtrapolator::get_maze() const{
    return maze;
}
const MazeMap& RoundExtrapolator::get_maze_map() const{
    return maze_map;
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

void RoundExtrapolator::add_shot(int id, unique_ptr<ShotExtrapolator>&& shot){
    game.shot_fired(shot->get_state().type);
    shots.insert(make_pair(id, move(shot)));
}
void RoundExtrapolator::remove_shot(int id){
    if(shots.count(id)) shots.erase(id);
}
const map<int, unique_ptr<ShotExtrapolator>>& RoundExtrapolator::get_shots() const{
    return shots;
}

void RoundExtrapolator::add_shrapnel(unique_ptr<ShrapnelExtrapolator>&& shrapnel){
    shrapnels.insert(move(shrapnel));
}
const set<unique_ptr<ShrapnelExtrapolator>>& RoundExtrapolator::get_shrapnels() const{
    return shrapnels;
}

void RoundExtrapolator::add_missile(int id, unique_ptr<MissileExtrapolator>&& missile){
    old_tank_state_savers.insert(missile.get());
    missiles.insert(make_pair(id, move(missile)));
}
void RoundExtrapolator::remove_missile(int id){
    if(missiles.count(id)) {
        old_tank_state_savers.erase(missiles[id].get());
        missiles.erase(id);
    }
}
const map<int, unique_ptr<MissileExtrapolator>>& RoundExtrapolator::get_missiles() const{
    return missiles;
}
MissileExtrapolator* RoundExtrapolator::get_missile(int id) const{
    if(missiles.count(id)) return missiles.at(id).get();
    return nullptr;
}

void RoundExtrapolator::add_mine(int id, unique_ptr<MineExtrapolator>&& mine){
    mines.insert(make_pair(id, move(mine)));
}
void RoundExtrapolator::remove_mine(int id){
    if(mines.count(id)) mines.erase(id);
}
const map<int, unique_ptr<MineExtrapolator>>& RoundExtrapolator::get_mines() const{
    return mines;
}

void RoundExtrapolator::add_death_ray(int id, unique_ptr<DeathRayData>&& death_ray){
    death_rays.insert(make_pair(id, move(death_ray)));
}
void RoundExtrapolator::remove_death_ray(int id){
    if(death_rays.count(id)) death_rays.erase(id);
}
const map<int, const unique_ptr<DeathRayData>>& RoundExtrapolator::get_death_rays() const{
    return death_rays;
}

void RoundExtrapolator::save_old_tank_state(int time, int index, const TankState& state){
    for(auto saver: old_tank_state_savers) saver->save_old_tank_state(time, index, state);
}