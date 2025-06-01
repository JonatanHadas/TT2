#ifndef _GAME_SETTINGS_OBSERVER_H
#define _GAME_SETTINGS_OBSERVER_H

#include "../data/game_settings.h"

class GameSettingsObserver{
public:
	virtual void init(const GameSettings& settings) {}

	virtual void on_player_added(int team, int color) {}
	virtual void on_player_removed(int player) {}
	virtual void on_player_indexed(int index, int player) {}

	virtual void on_player_name_changed(int player, string name) {}
	virtual void on_player_color_changed(int player, int color) {}

	virtual void on_teams_changed(bool using_teams) {}
	virtual void on_team_added() {}
	virtual void on_team_removed(int team_num) {}
	virtual void on_player_team_changed(int player, int team) {}

	virtual void on_team_name_changed(int team, string name) {}

	virtual void on_upgrade_changed(Upgrade::Type upgrade, bool allowed) {}

    virtual void on_scoring_method_changed(ScoringMethod method) {}
	virtual void on_win_criterion_changed(WinCriterion criterion) {}
	virtual void on_win_amount_changed(int amount) {}
	virtual void on_tie_break_changed(int threshold) {}

	virtual void set_host_player(int player) {}
	virtual void set_host() {}

	virtual void on_player_ready(int player, bool is_ready) {}
	virtual void on_reset_all_ready() {}
	virtual void on_countdown_started() {}
	virtual void on_game_started() {}
};

#endif
