#include "game_settings.h"

#include "../../utils/serialization.h"

GameSettings::GameSettings(
	ScoreSettings&& scores,
		vector<string>&& team_names,
		vector<int>&& teams,
		vector<int>&& colors,
        vector<string>&& names
) :
	scores(move(scores)),
	team_names(move(team_names)),
	teams(move(teams)),
	colors(move(colors)),
    names(move(names)) {
		
}

void GameSettings::serialize(ostream& output) const{
	serialize_value(output, scores);
	serialize_value(output, team_names);
	serialize_value(output, teams);
	serialize_value(output, colors);
	serialize_value(output, names);
}
GameSettings GameSettings::deserialize(istream& input){
	auto scores = deserialize_value<ScoreSettings>(input);
	auto team_names = deserialize_value<vector<string>>(input);
	auto teams = deserialize_value<vector<int>>(input);
	auto colors = deserialize_value<vector<int>>(input);
	auto names = deserialize_value<vector<string>>(input);
	return GameSettings(
		move(scores),
		move(team_names),
		move(teams),
		move(colors),
        move(names)
	);
}
