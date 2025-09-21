#ifndef _OBSERVED_SETTINGS_VIEW_H
#define _OBSERVED_SETTINGS_VIEW_H

#include "game_settings_view.h"
#include "game_settings_observer.h"

class ObservedGameSettings : public GameSettingsObserver, public GameSettingsView {
    GameSettings settings;
	vector<int> my_players;
	vector<int> host_players;
	vector<int> ready_players;

    bool host;
    bool ready;
    bool counting_down;
public:
    ObservedGameSettings();

    // View
	const GameSettings& get_settings() const;
	
	const vector<int>& get_my_players() const;
	
	const vector<int>& get_host_players() const;
	set<int> get_ready() const;
	
	bool am_i_host() const;
	bool am_i_ready() const;
	bool is_counting_down() const;

    // Observer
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
