#ifndef _GAME_DRAWER_H
#define _GAME_DRAWER_H

#include "../../game/data/game_settings.h"
#include "../../game/interface/game_view.h"
#include "../../game/interface/game_event_listener_hub.h"

#include "../utils/utils.h"
#include "../utils/texts.h"

#include "../utils/effects_manager.h"

#include "tank_images.h"

#include <memory>
#include <map>
#include <deque>
#include <SDL.h>

struct LaserData{
	int start = 0;
	deque<vector<TimePoint>> path;
	Point position = { .x = 0, .y = 0 };
	SDL_Color color;
};

class BoardDrawer : public GameEventListener{
	const GameSettings& settings;

	GameView* view;

	int maze_w, maze_h;
    int time;
	unique_ptr<Texture> texture, laser_layer;

	vector<TankImage> tank_images;
	unique_ptr<Texture> circle_texture, shrapnel_texture;
	map<int, LaserData> lasers;
	
	void initialize(SDL_Renderer* renderer);
	void resize_canvas(SDL_Renderer* renderer);
	
	void draw_background(SDL_Renderer* renderer);
	void draw_maze(SDL_Renderer* renderer);
	void draw_upgrades(SDL_Renderer* renderer);
	void draw_shots(SDL_Renderer* renderer);
	void draw_lasers(SDL_Renderer* renderer);
    void draw_laser_guides(SDL_Renderer* renderer);
	void draw_shrapnel(SDL_Renderer* renderer);
	void draw_tanks(SDL_Renderer* renderer);
	void draw_missiles(SDL_Renderer* renderer);
	void draw_death_rays(SDL_Renderer* renderer);
	void draw_mines(SDL_Renderer* renderer);
    
    EffectsManager background_effects, mine_effects, smoke_effects, shard_effects;
public:
	BoardDrawer(GameView* view, const GameSettings& settings);
	
	void draw(SDL_Renderer* renderer);
    void step();
    
    const TankImage& get_tank_image(int index) const;
	
	Texture& get_texture() const;
    
    void round_started();
    void player_died(int player);
    void player_stuck(int player, const Number& friction);
    void mine_placed(const MineDetails& mine);
    void missile_timer(const MissileDetails& missile, int target);
};

class GameDrawer{
	const GameSettings& settings;

	GameView* view;
    GameEventListenerHub* listener_hub;

	BoardDrawer board_drawer;
	bool is_initialized;
	int screen_width, screen_height;
    
    unique_ptr<Font> score_font;
    vector<vector<int>> teams;
    vector<Msg> team_names;
    vector<vector<Msg>> names;
    vector<int> last_scores;
    vector<unique_ptr<Msg>> scores;

	void init(SDL_Renderer* renderer);
public:
	GameDrawer(GameView* view, GameEventListenerHub* listener_hub, const GameSettings& settings);
    ~GameDrawer();
    
    GameDrawer(const GameDrawer&) = delete;
    GameDrawer(GameDrawer&&) = delete;
	
    GameDrawer& operator=(const GameDrawer&) = delete;
    GameDrawer& operator=(GameDrawer&&) = delete;
	
	void draw(SDL_Renderer* renderer);
	void step();
};

#endif
 