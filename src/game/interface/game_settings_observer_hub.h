#ifndef _GAME_SETTINGS_OBSERVER_HUB_H
#define _GAME_SETTINGS_OBSERVER_HUB_H

#include "game_settings_observer.h"
#include "game_settings_view.h"

#include <set>

using namespace std;

class GameSettingsObserverHub : public GameSettingsObserver{
	set<GameSettingsObserver*> observers;
    GameSettingsView* view;
public:
    explicit GameSettingsObserverHub(GameSettingsView* view);

	void add_observer(GameSettingsObserver* observer);
	void remove_observer(GameSettingsObserver* observer);
	void clear_observers();
	
	void init(const GameSettings& settings);

	void on_player_added(int team, int color);
	void on_player_removed(int player);
	void on_player_indexed(int index, int player);
	
	void on_player_name_changed(int player, string name);
	void on_player_color_changed(int player, int color);
	
	void on_teams_changed(bool using_teams);
	void on_team_added();
	void on_team_removed(int team_num);
	void on_player_team_changed(int player, int team);
	
	void on_team_name_changed(int team, string name);
	
	void on_upgrade_changed(Upgrade::Type upgrade, bool allowed);
	
    void on_scoring_method_changed(ScoringMethod method);
	void on_win_criterion_changed(WinCriterion criterion);
	void on_win_amount_changed(int amount);
	void on_tie_break_changed(int threshold);
	
	void set_host_player(int player);
	void set_host();
	
	void on_player_ready(int player, bool is_ready);
	void on_reset_all_ready();
	void on_countdown_started();
	void on_game_started();
};

#endif
