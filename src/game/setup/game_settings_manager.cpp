#include "game_settings_manager.h"

#include "../../utils/utils.h"

GameSettingsManager::Peer::Peer(GameSettingsManager& manager) :
	manager(manager),
	ready(false), starting(false) {
        
    manager.add_observer(this);    
}

GameSettingsManager::Peer::~Peer(){
	clear_observers();
    manager.remove_observer(this);
	
	while(players.size()){
		int player = players.back();
		players.pop_back();
		manager.remove_player(player);
	}
}

// Manipulator
void GameSettingsManager::Peer::add_player(){
	set_ready(false);
	
	int player = manager.add_player();
	int index = players.size();
	
	players.push_back(player);
	
	manager.on_player_ready(player, ready);

	if(manager.host == this) manager.set_host_player(player);

	this->on_player_indexed(index, player);
}

void GameSettingsManager::Peer::remove_player(int index){
	if(index < players.size()){
		set_ready(false);
		
		int player = pop_index(players, index);
		manager.remove_player(player);
	}
}

void GameSettingsManager::Peer::set_player_name(int index, string name){
	if(index < players.size()){
		set_ready(false);
		
		manager.set_player_name(players[index], name);
	}
}

void GameSettingsManager::Peer::set_player_color(int index, int color){
	if(index < players.size()){
		set_ready(false);
		
		manager.set_player_color(players[index], color);
	}
}

void GameSettingsManager::Peer::set_teams(bool using_teams){
	if(manager.host == this){
		manager.set_teams(using_teams);
	}
}

void GameSettingsManager::Peer::add_team(){
	if(manager.host == this){
		manager.add_team();
	}
}

void GameSettingsManager::Peer::remove_team(int team){
	if(manager.host == this){
		manager.remove_team(team);
	}
}

void GameSettingsManager::Peer::set_player_team(int index, int team){
	if(index < players.size()){
		set_ready(false);
		
		manager.set_player_team(players[index], team);
	}
}

void GameSettingsManager::Peer::set_team_name(int team, string name){
	for(auto player: players){
		if(manager.settings.teams[player] == team){
			manager.set_team_name(team, name);
			return;
		}
	}
}

void GameSettingsManager::Peer::set_allowed_upgrade(Upgrade::Type upgrade, bool allowed){
	if(manager.host == this){
		manager.set_allowed_upgrade(upgrade, allowed);
	}
}

void GameSettingsManager::Peer::set_scoring_method(ScoringMethod method){
	if(manager.host == this){
		manager.set_scoring_method(method);
	}
}

void GameSettingsManager::Peer::set_win_criterion(WinCriterion criterion){
	if(manager.host == this){
		manager.set_win_criterion(criterion);
	}
}

void GameSettingsManager::Peer::set_win_amount(int amount){
	if(manager.host == this){
		manager.set_win_amount(amount);
	}
}

void GameSettingsManager::Peer::set_tie_break(int threshold){
	if(manager.host == this){
		manager.set_tie_break(threshold);
	}
}

void GameSettingsManager::Peer::set_ready(bool is_ready){
	ready = is_ready;
	if(!ready) {
		for(auto& peer: manager.peers) peer->starting = false;
		manager.counting_down = false;
	}
	
	for(auto player: players){
		manager.set_player_ready(player, is_ready);
	}
}

void GameSettingsManager::Peer::start_countdown(){
	if(manager.host == this){
		manager.start_countdown();
	}
}

void GameSettingsManager::Peer::start_game(){
	starting = true;
}

// View
const GameSettings& GameSettingsManager::Peer::get_settings() const{
	return manager.settings;
}

const vector<int>& GameSettingsManager::Peer::get_my_players() const{
	return players;
}

const vector<int>& GameSettingsManager::Peer::get_host_players() const{
	return manager.host->players;
}

set<int> GameSettingsManager::Peer::get_ready() const{
	set<int> players;

	for(auto& peer: manager.peers){
		if(peer.get() != manager.host && !peer->ready) continue;
		for(auto player: peer->players){
			players.insert(player);
		}
	}
	
	return players;
}

bool GameSettingsManager::Peer::am_i_host() const{
	return manager.host == this;
}

bool GameSettingsManager::Peer::am_i_ready() const{
	return ready || am_i_host();
}

bool GameSettingsManager::Peer::is_counting_down() const{
	return manager.counting_down;
}

void GameSettingsManager::Peer::init_observer(GameSettingsObserver* observer){
	observer->init(manager.settings);
	
	for(int i = 0; i < players.size(); i++){
		observer->on_player_indexed(i, players[i]);
	}
	
	for(auto& peer: manager.peers){
		for(auto player: peer->players){
			observer->on_player_ready(player, peer->ready);
		}
	}
	for(auto player: manager.host->players){
		observer->set_host_player(player);
	}
	
	if(manager.host == this) observer->set_host();
	if(manager.counting_down) observer->on_countdown_started();
}


GameSettingsManager::GameSettingsManager(const GameSettings& settings) :
	settings(settings),
	counting_down(false),
	host(nullptr) {}
    
void GameSettingsManager::init_observer(GameSettingsObserver* observer) {}

GameSettingsManager::Peer* GameSettingsManager::create_peer(){
	auto peer = make_unique<GameSettingsManager::Peer>(*this);
	auto ptr = peer.get();
	
	if(host == nullptr) {
		host = ptr;
		peer->ready = true;
	}
	
	peers.insert(move(peer));
	return ptr;
}

void GameSettingsManager::remove_peer(GameSettingsManager::Peer* peer){
	for(auto it = peers.begin(); it != peers.end(); it++){
		if(it->get() == peer){
			if(host == it->get()) host = nullptr;
			peers.erase(it);
			
			if(host == nullptr && peers.size()){
				host = peers.begin()->get();
				host->ready = true;
				
				host->set_host();
				
				for(auto player: host->players){
					this->set_host_player(player);
				}
			}
			
			return;
		}
	}
}

int get_free_color(const vector<int>& colors){
	set<int> color_set(colors.begin(), colors.end());
	for(int i = 0; i <= colors.size(); i++){
		if(!color_set.count(i)) return i;
	}
	return -1;  // Should never happen
}

int GameSettingsManager::add_player(){
	int player = settings.teams.size();
	int color = get_free_color(settings.colors);
	
	if(!settings.team_names.size()) settings.team_names.push_back("");
	int team = settings.team_names.size() - 1;
	
	settings.teams.push_back(team);
	settings.names.push_back("");
	settings.colors.push_back(color);
	
	this->on_player_added(team, color);
	
	return player;
}

void GameSettingsManager::remove_player(int player){
	counting_down = false;
	
	for(auto& peer: peers){
		for(auto& peer_player: peer->players){
			if(peer_player > player) peer_player--;
		}
	}

	remove_index(settings.teams, player);
	remove_index(settings.names, player);
	remove_index(settings.colors, player);

	this->on_player_removed(player);
}

void GameSettingsManager::set_player_name(int player, string name){
	settings.names[player] = name;
	
	this->on_player_name_changed(player, name);
}

void GameSettingsManager::set_player_color(int player, int color){
	if(count(settings.colors, color)) return;

	settings.colors[player] = color;
	
	this->on_player_color_changed(player, color);
}

void GameSettingsManager::set_teams(bool using_teams){
	settings.using_teams = using_teams;
	
	this->on_teams_changed(using_teams);
}

void GameSettingsManager::add_team(){
	settings.team_names.push_back("");
	
	this->on_team_added();
}

void GameSettingsManager::remove_team(int team){
	if(settings.team_names.size() <= 1) return;

	remove_index(settings.team_names, team);
	for(auto& player_team: settings.teams){
		if(player_team >= team && player_team > 0) player_team--;
	}
	
	this->on_team_removed(team);
}

void GameSettingsManager::set_player_team(int player, int team){
	settings.teams[player] = team;
	
	this->on_player_team_changed(player, team);
}

void GameSettingsManager::set_team_name(int team, string name){
	settings.team_names[team] = name;
	
	this->on_team_name_changed(team, name);
}

void GameSettingsManager::set_allowed_upgrade(Upgrade::Type upgrade, bool allowed){
	if(allowed) settings.allowed_upgrades.insert(upgrade);
	else settings.allowed_upgrades.erase(upgrade);
	
	this->on_upgrade_changed(upgrade, allowed);
}

void GameSettingsManager::set_scoring_method(ScoringMethod method){
	reset_all_ready();
	settings.scores.method = method;
	
	this->on_scoring_method_changed(method);
}

void GameSettingsManager::set_win_criterion(WinCriterion criterion){
	reset_all_ready();
	settings.scores.criterion = criterion;
	
	this->on_win_criterion_changed(criterion);
}

void GameSettingsManager::set_win_amount(int amount){
	reset_all_ready();
	if(amount < 0) return;
	settings.scores.amount = amount;
	
	this->on_win_amount_changed(amount);
}

void GameSettingsManager::set_tie_break(int threshold){
	reset_all_ready();
	if(threshold < 0) return;
	settings.scores.tie_break_threshold = threshold;
	
	this->on_tie_break_changed(threshold);
}

void GameSettingsManager::reset_all_ready(){
	counting_down = false;
	
	for(auto& peer: peers){
		peer->ready = false;
		peer->starting = false;
	}
	
	this->on_reset_all_ready();
}

void GameSettingsManager::set_player_ready(int player, bool is_ready){
	this->on_player_ready(player, is_ready);
}

void GameSettingsManager::start_countdown(){
	if(check_ready()){
		counting_down = true;
		this->on_countdown_started();
	}
}

bool GameSettingsManager::check_ready(){
	for(auto& peer: peers){
		if(peer->players.size() && !(peer->ready || peer.get() == host)) return false;
	}
	return true;
}

bool GameSettingsManager::get_all_starting() const{
	for(auto& peer: peers){
		if(peer->players.size() && !peer->starting) return false;
	}
	return counting_down;
}

void GameSettingsManager::start_all(){
	counting_down = false;
	reset_all_ready();
	
	this->on_game_started();
}

const GameSettings& GameSettingsManager::get_settings() const{
	return settings;
}
