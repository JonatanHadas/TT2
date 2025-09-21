#include "game_settings_observer_hub.h"

GameSettingsObserverHub::GameSettingsObserverHub(GameSettingsView* view) : view(view) {}

void GameSettingsObserverHub::add_observer(GameSettingsObserver* observer){
    if(view != nullptr){
        observer->init(view->get_settings());

        const auto& players = view->get_my_players();
        for(int i = 0; i < players.size(); i++){
            observer->on_player_indexed(i, players[i]);
        }
        for(auto player: view->get_ready()) observer->on_player_ready(player, true);
        for(auto player: view->get_host_players()) observer->set_host_player(player);
        
        if(view->am_i_host()) observer->set_host();
        if(view->is_counting_down()) observer->on_countdown_started();
    }
	observers.insert(observer);
}

void GameSettingsObserverHub::remove_observer(GameSettingsObserver* observer){
	observers.erase(observer);
}

void GameSettingsObserverHub::clear_observers(){
	observers.clear();
}

void GameSettingsObserverHub::init(const GameSettings& settings){
    for(auto observer: observers) observer->init(settings);
}

void GameSettingsObserverHub::on_player_added(int team, int color){
    for(auto observer: observers) observer->on_player_added(team, color);
}
void GameSettingsObserverHub::on_player_removed(int player){
    for(auto observer: observers) observer->on_player_removed(player);
}
void GameSettingsObserverHub::on_player_indexed(int index, int player){
    for(auto observer: observers) observer->on_player_indexed(index, player);
}

void GameSettingsObserverHub::on_player_name_changed(int player, string name){
    for(auto observer: observers) observer->on_player_name_changed(player, name);
}
void GameSettingsObserverHub::on_player_color_changed(int player, int color){
    for(auto observer: observers) observer->on_player_color_changed(player, color);
}

void GameSettingsObserverHub::on_teams_changed(bool using_teams){
    for(auto observer: observers) observer->on_teams_changed(using_teams);
}
void GameSettingsObserverHub::on_team_added(){
    for(auto observer: observers) observer->on_team_added();
}
void GameSettingsObserverHub::on_team_removed(int team_num){
    for(auto observer: observers) observer->on_team_removed(team_num);
}
void GameSettingsObserverHub::on_player_team_changed(int player, int team){
    for(auto observer: observers) observer->on_player_team_changed(player, team);
}

void GameSettingsObserverHub::on_team_name_changed(int team, string name){
    for(auto observer: observers) observer->on_team_name_changed(team, name);
}

void GameSettingsObserverHub::on_upgrade_changed(Upgrade::Type upgrade, bool allowed){
    for(auto observer: observers) observer->on_upgrade_changed(upgrade, allowed);
}

void GameSettingsObserverHub::on_scoring_method_changed(ScoringMethod method){
    for(auto observer: observers) observer->on_scoring_method_changed(method);
}
void GameSettingsObserverHub::on_win_criterion_changed(WinCriterion criterion){
    for(auto observer: observers) observer->on_win_criterion_changed(criterion);
}
void GameSettingsObserverHub::on_win_amount_changed(int amount){
    for(auto observer: observers) observer->on_win_amount_changed(amount);
}
void GameSettingsObserverHub::on_tie_break_changed(int threshold){
    for(auto observer: observers) observer->on_tie_break_changed(threshold);
}

void GameSettingsObserverHub::set_host_player(int player){
    for(auto observer: observers) observer->set_host_player(player);
}
void GameSettingsObserverHub::set_host(){
    for(auto observer: observers) observer->set_host();
}

void GameSettingsObserverHub::on_player_ready(int player, bool is_ready){
    for(auto observer: observers) observer->on_player_ready(player, is_ready);
}
void GameSettingsObserverHub::on_reset_all_ready(){
    for(auto observer: observers) observer->on_reset_all_ready();
}
void GameSettingsObserverHub::on_countdown_started(){
    for(auto observer: observers) observer->on_countdown_started();
}
void GameSettingsObserverHub::on_game_started(){
    for(auto observer: observers) observer->on_game_started();
}
