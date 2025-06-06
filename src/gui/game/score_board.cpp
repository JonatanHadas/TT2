#include "score_board.h"

#include "../utils/colors.h"
#include "../utils/sounds.h"
#include "../game/tank_images.h"

#include <algorithm>

#define MIN_TIME 60

const auto& GAME_END_SOUND = register_sound("game_end", 1.0);

Texture get_tank_icon(SDL_Renderer* renderer, int color){
    return move(TANK_TEXTURES[color]->get_tank_image(renderer).icon);
}

PlayerDisplay::PlayerDisplay(SDL_Renderer* renderer, string name, const Font& font, int color) :
    name(name, text_color, font, renderer),
    icon(move(get_tank_icon(renderer, color))) {}

const Msg& PlayerDisplay::get_name() const{
    return name;
}
const Texture& PlayerDisplay::get_icon() const{
    return icon;
}


ScoreDisplay::ScoreDisplay(SDL_Renderer* renderer, string name, int score, const Font& font, unique_ptr<Texture>&& icon) :
    name(name, text_color, font, renderer),
    score(to_string(score), text_color, font, renderer),
    name_text(name), icon(move(icon)) {}

ScoreDisplay::ScoreDisplay(SDL_Renderer* renderer, string name, int score, const Font& font) :
    ScoreDisplay(renderer, name, score, font, nullptr) {}
ScoreDisplay::ScoreDisplay(SDL_Renderer* renderer, string name, int score, const Font& font, int color) :
    ScoreDisplay(renderer, name, score, font, make_unique<Texture>(move(get_tank_icon(renderer, color)))) {}

void ScoreDisplay::add_player(PlayerDisplay&& player){
    players.push_back(move(player));
}

const string& ScoreDisplay::get_name_text() const{
    return name_text;
}
const Msg& ScoreDisplay::get_name() const{
    return name;
}
const Msg& ScoreDisplay::get_score() const{
    return score;
}
const unique_ptr<Texture>& ScoreDisplay::get_icon() const{
    return icon;
}
const vector<PlayerDisplay>& ScoreDisplay::get_players() const{
    return players;
}


ScoreBoard::ScoreBoard(const GameSettings& settings, GameView* view) :
	settings(settings),
	scores(view->get_scores()),
	start(true),
	timer(MIN_TIME) {}
	
static string default_name(const char* type, int index){
	char name[50];
	snprintf(name, 50, "%s-%d", type, index);
	return name;
}

#define INACTIVE_MULTIPLIER 0.2

#define TEXT_H 0.04
#define TITLE_H 0.1

static const auto& SCORE_FONT = register_font(40);
static const auto& TITLE_FONT = register_font(80);

void ScoreBoard::init(SDL_Renderer* renderer){
	SDL_GetRendererOutputSize(renderer, &screen_width, &screen_height);
	
	vector<int> order;
	for(int i = 0; i < scores.size(); i++) order.push_back(i);
	
	sort(order.begin(), order.end(), [&](int first, int second){
		return scores[first] > scores[second];
	});
	
	int winner_amount = 1;
	for(; winner_amount < order.size() && scores[order[winner_amount]] == scores[order[0]]; winner_amount++);
	
	vector<string> name_texts;
    
    Font font(*SCORE_FONT, screen_height * TEXT_H);
	
	if(settings.using_teams){
		vector<int> inverse_order(order.size());

		for(int i = 0; i < order.size(); i++){
			auto team = order[i];
			
			inverse_order[team] = i;
			
            score_displays.push_back(ScoreDisplay(
                renderer,
                settings.team_names[team].size() ? settings.team_names[team] : default_name("team", team),
                scores[team], font
            ));
        }

		for(int player = 0; player < settings.teams.size(); player++){
			score_displays[inverse_order[settings.teams[player]]].add_player(PlayerDisplay(
                renderer,
                (settings.names[player].size() ? settings.names[player] : default_name("player", player)),
                font, settings.colors[player]
            ));
		}
	}
	else{
		for(auto player: order){
            score_displays.push_back(ScoreDisplay(
                renderer,
                settings.names[player].size() ? settings.names[player] : default_name("player", player),
                scores[player], font,
                settings.colors[player]
            ));
		}
	}
	
	string text = "";
	if(winner_amount == 1){
		text = settings.using_teams ? "Team " : "";
		text += score_displays[0].get_name_text();
	}
	else{
		text = settings.using_teams ? "Teams " : "";
		for(int i = 0; i < winner_amount; i++){
			if(i == winner_amount - 1) text += " and ";
			else if(i > 0) text += ", ";
			
			text += score_displays[i].get_name_text();
		}
	}
	text += " won the game";
	
	title = make_unique<Msg>(
		text,
		text_color,
		Font(*TITLE_FONT, screen_height * TITLE_H),
		renderer
	);
}

bool ScoreBoard::step(){
	if(start){
		GAME_END_SOUND->play();
		start = false;
	}
	if(timer) timer--;
	return false;
}

bool ScoreBoard::handle_event(const SDL_Event& event){
	switch(event.type){
	case SDL_MOUSEBUTTONDOWN:
	case SDL_KEYDOWN:
		if(!timer) return true;
	}
	return false;
}

#define TITLE_Y 0.1
#define SCORES_Y 0.21
#define TITLE_X 0.05
#define PLAYER_X 0.07
#define SCORES_X 0.95
#define SCORES_DY 0.06
#define ICON_H 0.05
#define ICON_ASPECT (100./55)
#define MARGIN 0.01

void ScoreBoard::draw(SDL_Renderer* renderer){
	if(title.get() == nullptr) init(renderer);
	
	SDL_SetRenderDrawColor(renderer, bg_color.r, bg_color.g, bg_color.b, bg_color.a);
	SDL_RenderClear(renderer);
	
	title->render_centered(screen_width * TITLE_X, screen_height * TITLE_Y, Alignment::LEFT);
	
    SDL_Rect icon_rect;
    icon_rect.h = screen_height * ICON_H;
    icon_rect.w = icon_rect.h * ICON_ASPECT;

    int margin = screen_width * MARGIN;
    int score_x = screen_width * SCORES_X;

	int y = screen_height * SCORES_Y;
	for(const auto& score: score_displays){
        int text_x = screen_width * TITLE_X;
        if(score.get_icon() != nullptr){
            icon_rect.x = text_x;
            icon_rect.y = y - icon_rect.h / 2;
            text_x += icon_rect.w + margin;
            
            SDL_RenderCopy(renderer, score.get_icon()->get(), NULL, &icon_rect);
        }
		
        score.get_name().render_centered(text_x, y, Alignment::LEFT);
		score.get_score().render_centered(score_x, y, Alignment::RIGHT);
        
        SDL_SetRenderDrawColor(
            renderer,
            active_color.r,
            active_color.g,
            active_color.b,
            active_color.a
        );
        SDL_RenderDrawLine(
            renderer,
            text_x + score.get_name().get_width() + margin, y,
            score_x - score.get_score().get_width() - margin, y
        );
        
		y += screen_height * SCORES_DY;
		
		for(auto& player: score.get_players()){
            icon_rect.x = screen_width * PLAYER_X;
            icon_rect.y = y - icon_rect.h / 2;
            
            SDL_RenderCopy(renderer, player.get_icon().get(), NULL, &icon_rect);
            
            int text_x = icon_rect.x + icon_rect.w + margin;
			player.get_name().render_centered(text_x, y, Alignment::LEFT);
			
			y += screen_height * SCORES_DY;
		}	
	}
}
