#ifndef _WINNER_DISPLAY_H
#define _WINNER_DISPLAY_H

#include "../gui.h"
#include "../utils/texts.h"

#include "../../game/interface/game_view.h"
#include "../../game/data/game_settings.h"

#include <vector>
#include <memory>

using namespace std;

class PlayerDisplay{
    Msg name;
    Texture icon;
public:
    PlayerDisplay(SDL_Renderer* renderer, string name, const Font& font, int color);
    
    const Msg& get_name() const;
    const Texture& get_icon() const;
};

class ScoreDisplay{
    string name_text;
    Msg name;
    Msg score;
    unique_ptr<Texture> icon;
    vector<PlayerDisplay> players;

    ScoreDisplay(SDL_Renderer* renderer, string name, int score, const Font& font, unique_ptr<Texture>&& icon);
public:
    ScoreDisplay(SDL_Renderer* renderer, string name, int score, const Font& font);
    ScoreDisplay(SDL_Renderer* renderer, string name, int score, const Font& font, int color);
    
    void add_player(PlayerDisplay&& player);
    
    const string& get_name_text() const;
    const Msg& get_name() const;
    const Msg& get_score() const;
    const unique_ptr<Texture>& get_icon() const;
    const vector<PlayerDisplay>& get_players() const;
};

class ScoreBoard : public Gui {
	const GameSettings settings;
	const vector<int> scores;
	
	int timer;
	bool start;
	
	int screen_width, screen_height;

    vector<ScoreDisplay> score_displays;
	
	unique_ptr<Msg> title;
	
	void init(SDL_Renderer* renderer);	
public:
	ScoreBoard(const GameSettings& settings, GameView* view);
	
	bool step();
	bool handle_event(const SDL_Event& event);
	void draw(SDL_Renderer* renderer);
};

#endif
