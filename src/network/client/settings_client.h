#ifndef _SETTINGS_CLIENT_H
#define _SETTINGS_CLIENT_H

#include "../utils/packet_router.h"
#include "../utils/client.h"
#include "../../game/interface/game_settings_observer.h"
#include "../../game/interface/game_settings_manipulator.h"

class SettingsClient : public GameSettingsManipulator{
    Client& client;
    
    void send(const string& packet);
public:
    SettingsClient(Client& client);
    
    static unique_ptr<PacketHandler> create_handler(GameSettingsObserver& observer);

	void add_player();
	void remove_player(int index);
	
	void set_player_name(int index, string name);
	void set_player_color(int index, int color);
	
	void set_teams(bool using_teams);
	void add_team();
	void remove_team(int team);
	void set_player_team(int index, int team);
	
	void set_team_name(int team, string name);
	
	void set_allowed_upgrade(Upgrade::Type upgrade, bool allowed);
	
	void set_win_criterion(WinCriterion criterion);
	void set_scoring_method(ScoringMethod method);
	void set_win_amount(int amount);
	void set_tie_break(int threshold);
	
	void set_ready(bool is_ready);
	void start_countdown();
	void start_game();
};

#endif
