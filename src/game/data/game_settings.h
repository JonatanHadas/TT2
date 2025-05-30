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
		int team_num,
		vector<int>&& teams,
		vector<int>&& colors
	);

	ScoreSettings scores;
	int team_num;
	vector<int> teams;
	vector<int> colors;

	void serialize(ostream& output) const;
	static GameSettings deserialize(istream& input);
};

#endif
