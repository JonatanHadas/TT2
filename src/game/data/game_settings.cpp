#include "game_settings.h"

#include "../../utils/serialization.h"

GameSettings::GameSettings(
	ScoreSettings&& scores,
    bool using_teams,
    vector<string>&& team_names,
    vector<int>&& teams,
    vector<int>&& colors,
    vector<string>&& names,
    set<Upgrade::Type>&& allowed_upgrades
) :
	scores(move(scores)),
	team_names(move(team_names)),
	teams(move(teams)),
	colors(move(colors)),
    names(move(names)),
    allowed_upgrades(move(allowed_upgrades)) {
		
}

int GameSettings::get_team_num() const{
    return using_teams ? team_names.size() : names.size();
}
vector<int> GameSettings::get_teams() const{
    if(using_teams) return teams;
    
    vector<int> result;
    for(int i = 0; i < names.size(); i++){
        result.push_back(i);
    }
    return result;
}


void GameSettings::serialize(ostream& output) const{
	serialize_value(output, scores);
	serialize_value(output, team_names);
	serialize_value(output, teams);
	serialize_value(output, colors);
	serialize_value(output, names);
    serialize_value(output, allowed_upgrades);
    serialize_value(output, using_teams);
}
GameSettings GameSettings::deserialize(istream& input){
	auto scores = deserialize_value<ScoreSettings>(input);
	auto team_names = deserialize_value<vector<string>>(input);
	auto teams = deserialize_value<vector<int>>(input);
	auto colors = deserialize_value<vector<int>>(input);
	auto names = deserialize_value<vector<string>>(input);
    auto allowed_upgrades = deserialize_value<set<Upgrade::Type>>(input);
    auto using_teams = deserialize_value<bool>(input);
	return GameSettings(
		move(scores),
        using_teams,
		move(team_names),
		move(teams),
		move(colors),
        move(names),
        move(allowed_upgrades)
	);
}
