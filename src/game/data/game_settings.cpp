#include "game_settings.h"

#include "../../utils/serialization.h"

GameSettings::GameSettings(
	ScoreSettings&& scores,
	int team_num,
	vector<int>&& teams,
	vector<int>&& colors
) :
	scores(move(scores)),
	team_num(team_num),
	teams(move(teams)),
	colors(move(colors)) {
		
}

void GameSettings::serialize(ostream& output) const{
	serialize_value(output, scores);
	serialize_value(output, team_num);
	serialize_value(output, teams);
	serialize_value(output, colors);
}
GameSettings GameSettings::deserialize(istream& input){
	auto scores = deserialize_value<ScoreSettings>(input);
	auto team_num = deserialize_value<int>(input);
	auto teams = deserialize_value<vector<int>>(input);
	auto colors = deserialize_value<vector<int>>(input);
	return GameSettings(
		move(scores),
		team_num,
		move(teams),
		move(colors)
	);
}
