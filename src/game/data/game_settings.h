#ifndef _GAME_SETTINGS_H
#define _GAME_SETTINGS_H

#include "game_objects.h"

#include <vector>
#include <iostream>

using namespace std;

class GameSettings{
public:
	GameSettings(
		ScoreSettings&& scores,
		vector<string>&& team_names,
		vector<int>&& teams,
		vector<int>&& colors,
        vector<string>&& names
	);

	ScoreSettings scores;
	vector<string> team_names;
	vector<int> teams;
	vector<int> colors;
    vector<string> names;

	void serialize(ostream& output) const;
	static GameSettings deserialize(istream& input);
};

#endif
