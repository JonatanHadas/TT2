#ifndef _GAME_SETTINGS_H
#define _GAME_SETTINGS_H

#include "game_objects.h"

#include <vector>
#include <set>
#include <iostream>

using namespace std;

class GameSettings{
public:
	GameSettings(
		ScoreSettings&& scores,
		bool using_teams,
		vector<string>&& team_names,
		vector<int>&& teams,
		vector<int>&& colors,
        vector<string>&& names,
        set<Upgrade::Type>&& allowed_upgrades
	);

	ScoreSettings scores;
	bool using_teams;
	vector<string> team_names;
	vector<int> teams;
	vector<int> colors;
    vector<string> names;
    set<Upgrade::Type> allowed_upgrades;
    
    int get_team_num() const;
    vector<int> get_teams() const;

	void serialize(ostream& output) const;
	static GameSettings deserialize(istream& input);
};

#endif
