#include "observed_game_settings.h"

#include "../data/default_settings.h"
#include "../../utils/utils.h"

ObservedGameSettings::ObservedGameSettings() : 
    settings(DEFAULT_SETTINGS),
    host(false), ready(false),
    counting_down(false) {}

const GameSettings& ObservedGameSettings::get_settings() const{
    return settings;
}

const vector<int>& ObservedGameSettings::get_my_players() const{
    return my_players;
}

const vector<int>& ObservedGameSettings::get_host_players() const{
    return host_players;
}
set<int> ObservedGameSettings::get_ready() const{
	set<int> ready;
	for(auto player: ready_players) ready.insert(player);
	for(auto player: host_players) ready.insert(player);
	
	return ready;
}

bool ObservedGameSettings::am_i_host() const{
    return host;
}
bool ObservedGameSettings::am_i_ready() const{
    return ready;
}
bool ObservedGameSettings::is_counting_down() const{
    return counting_down;
}

void ObservedGameSettings::init(const GameSettings& settings){
    this->settings = settings;
}

void ObservedGameSettings::on_player_added(int team, int color){
	if(settings.team_names.empty()) settings.team_names.push_back("");
	
	settings.teams.push_back(team);
	settings.colors.push_back(color);
	settings.names.push_back("");
}
void ObservedGameSettings::on_player_removed(int player){
	erase(my_players, player);
	erase(host_players, player);
	erase(ready_players, player);
	
	for(auto& my_player: my_players){
		if(my_player > player) my_player--;
	}
	for(auto& host_player: host_players){
		if(host_player > player) host_player--;
	}
	for(auto& ready_player: ready_players){
		if(ready_player > player) ready_player--;
	}
	
	remove_index(settings.teams, player);
	remove_index(settings.colors, player);
	remove_index(settings.names, player);
}
void ObservedGameSettings::on_player_indexed(int index, int player){
	while(my_players.size() <= index) my_players.push_back(-1);
	my_players[index] = player;    
}

void ObservedGameSettings::on_player_name_changed(int player, string name){
	settings.names[player] = name;
}
void ObservedGameSettings::on_player_color_changed(int player, int color){
	settings.colors[player] = color;
}

void ObservedGameSettings::on_teams_changed(bool using_teams){
	settings.using_teams = using_teams;
}
void ObservedGameSettings::on_team_added(){
	settings.team_names.push_back("");
}
void ObservedGameSettings::on_team_removed(int team_num){
	remove_index(settings.team_names, team_num);
	
	for(auto& team: settings.teams){
		if(team >= team_num) team--;
	}
}
void ObservedGameSettings::on_player_team_changed(int player, int team){
	settings.teams[player] = team;
}

void ObservedGameSettings::on_team_name_changed(int team, string name){
	settings.team_names[team] = name;
}

void ObservedGameSettings::on_upgrade_changed(Upgrade::Type upgrade, bool allowed){
	if(allowed) settings.allowed_upgrades.insert(upgrade);
	else settings.allowed_upgrades.erase(upgrade);
}

void ObservedGameSettings::on_scoring_method_changed(ScoringMethod method){
	settings.scores.method = method;
}
void ObservedGameSettings::on_win_criterion_changed(WinCriterion criterion){
	settings.scores.criterion = criterion;
}
void ObservedGameSettings::on_win_amount_changed(int amount){
	settings.scores.amount = amount;
}
void ObservedGameSettings::on_tie_break_changed(int threshold){
	settings.scores.tie_break_threshold = threshold;
}

void ObservedGameSettings::set_host_player(int player){
	host_players.push_back(player);
}
void ObservedGameSettings::set_host(){
	host = true;
}

void ObservedGameSettings::on_player_ready(int player, bool is_ready){
	if(count(my_players, player)) ready = is_ready || host;

	if(is_ready) ready_players.push_back(player);
	else{
		erase(ready_players, player);
		counting_down = false;
	}
}
void ObservedGameSettings::on_reset_all_ready(){
	counting_down = false;
	ready = host;
	ready_players.clear();
}
void ObservedGameSettings::on_countdown_started(){
	counting_down = true;
}
void ObservedGameSettings::on_game_started(){
	counting_down = false;
}
