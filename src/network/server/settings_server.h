#ifndef _SETTINGS_SERVER_H
#define _SETTINGS_SERVER_H

#include "../utils/network.h"
#include "../utils/packet_router.h"
#include "../../game/setup/game_settings_manager.h"


class SettingsServerPeer : private GameSettingsObserver{
    Peer& peer;
    GameSettingsManager& manager;
    GameSettingsManager::Peer* settings;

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
    
    void send(const string& packet);
public:
    SettingsServerPeer(Peer& peer, GameSettingsManager& manager);
    ~SettingsServerPeer();
    
    SettingsServerPeer(SettingsServerPeer&&) = delete;
    SettingsServerPeer(const SettingsServerPeer&) = delete;
    
    SettingsServerPeer& operator=(SettingsServerPeer&&) = delete;
    SettingsServerPeer& operator=(const SettingsServerPeer&) = delete;
    
    unique_ptr<PacketHandler> create_handler();
    const vector<int>& get_players() const;
};

#endif
