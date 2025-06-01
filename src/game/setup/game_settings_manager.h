#ifndef _GAME_SETTINGS_MANAGER_H
#define _GAME_SETTINGS_MANAGER_H

#include "../interface/game_settings_view.h"
#include "../interface/game_settings_manipulator.h"
#include "../interface/game_settings_observer.h"
#include "../interface/game_settings_observer_hub.h"

#include <memory>

using namespace std;

class GameSettingsManager : public GameSettingsObserverHub{
public:
	class Peer : public GameSettingsView, public GameSettingsManipulator, public GameSettingsObserverHub{
		friend GameSettingsManager;
		
		GameSettingsManager& manager;
		
		vector<int> players;

		bool ready;	
		bool starting;
	protected:
		void init_observer(GameSettingsObserver* observer);
	public:
		Peer(GameSettingsManager& manager);

		Peer(const Peer&) = delete;
		Peer(Peer&&) = delete;
		
		~Peer();
		
		Peer& operator=(const Peer&) = delete;
		Peer& operator=(Peer&&) = delete;

		// Manipulator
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
		
		void set_scoring_method(ScoringMethod method);
		void set_win_criterion(WinCriterion criterion);
		void set_win_amount(int amount);
		void set_tie_break(int threshold);
		
		void set_ready(bool is_ready);
		void start_countdown();
		void start_game();
		
		// View
		const GameSettings& get_settings() const;
		
		const vector<int>& get_my_players() const;
		
		const vector<int>& get_host_players() const;
		set<int> get_ready() const;
		
		bool am_i_host() const;
		bool am_i_ready() const;
		
		bool is_counting_down() const;
	};
private:
	friend GameSettingsManager::Peer;
	GameSettings settings;
	
	set<unique_ptr<GameSettingsManager::Peer>> peers;
	GameSettingsManager::Peer* host;
	
	bool counting_down;
	
	int add_player();
	void remove_player(int player);
	
	void set_player_name(int player, string name);
	void set_player_color(int player, int color);
	
	void set_teams(bool using_teams);
	void add_team();
	void remove_team(int team);
	void set_player_team(int player, int team);
	
	void set_team_name(int team, string name);
	
	void set_allowed_upgrade(Upgrade::Type upgrade, bool allowed);
	
	void set_scoring_method(ScoringMethod method);
	void set_win_criterion(WinCriterion criterion);
	void set_win_amount(int amount);
	void set_tie_break(int threshold);
	
	void reset_all_ready();
	void set_player_ready(int player, bool is_ready);
	void start_countdown();

	bool check_ready();
protected:
    void init_observer(GameSettingsObserver* observer);
public:
	GameSettingsManager(const GameSettings& settings);

	GameSettingsManager::Peer* create_peer();
	void remove_peer(GameSettingsManager::Peer* peer);
	
	bool get_all_starting() const;
	void start_all();
	
	const GameSettings& get_settings() const;
};

#endif
