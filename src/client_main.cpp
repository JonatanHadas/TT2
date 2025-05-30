#include <iostream>
#include <SDL.h>
#include <SDL_image.h>
#include <SDL_ttf.h>

#include "gui/gui.h"
#include "gui/utils/images.h"
#include "gui/game/game_gui.h"
#include "gui/controls/keyset.h"
#include "game/logic/game.h"

using namespace std;

SDL_Window*  screen;
SDL_Renderer* renderer;

enum class StatusCode: int{
    SUCCESS = 0,
    INIT_SDL = 1,
    INIT_IMG = 2,
    INIT_TTF = 3,
    LOAD_FONTS = 0x11,
    LOAD_IMAGES = 0x12,
    OPEN_WINDOW = 0x21,
    OPEN_RENDERER = 0x22
};

void close_rend(){
	SDL_DestroyRenderer(renderer);
}
void close_window(){
	SDL_DestroyWindow(screen);
}

int main(int argc, char** argv){
	if(SDL_Init(SDL_INIT_EVERYTHING) < 0){
		cerr << "Error initializing SDL:" << endl << SDL_GetError() << endl;
		return (int)StatusCode::INIT_SDL;
	}
	atexit(SDL_Quit);

	if(!(IMG_Init(IMG_INIT_PNG) & IMG_INIT_PNG)){
		cerr << "Error initializing SDL_image:" << endl << IMG_GetError() << endl;
		return (int)StatusCode::INIT_IMG;
	}
	atexit(IMG_Quit);
	
	if(TTF_Init() < 0){
		cerr << "Error initializing SDL_ttf:" << endl << TTF_GetError() << endl;
        return (int)StatusCode::INIT_TTF;
	}
	atexit(TTF_Quit);
    
    if(!load_fonts()){
		cerr << "Error while loading fonts" << endl << SDL_GetError() << TTF_GetError() << endl;
        return (int)StatusCode::LOAD_FONTS;
    }

	screen = SDL_CreateWindow(
		"Tank Trouble",
		SDL_WINDOWPOS_UNDEFINED, SDL_WINDOWPOS_UNDEFINED, 
		//960, 640, 0);
		0, 0,
		SDL_WINDOW_FULLSCREEN_DESKTOP
	);
		
	if(screen == NULL){
		cerr << "Error while opening window:" << endl << SDL_GetError() << endl;
		return (int)StatusCode::OPEN_WINDOW;
	}
	atexit(close_window);
	
	renderer = SDL_CreateRenderer(screen, -1,SDL_RENDERER_TARGETTEXTURE);
	if(renderer == NULL){
		cerr << "Error while opening renderer:" << endl << SDL_GetError() << endl;
		return (int)StatusCode::OPEN_RENDERER;
	}
	atexit(close_rend);

	if(!load_images(renderer)){
		cerr << "Error while loading images" << endl << SDL_GetError() << IMG_GetError() << endl;
		return (int)StatusCode::LOAD_IMAGES;
	}

	SDL_SetHint(SDL_HINT_RENDER_SCALE_QUALITY, "best");

	int screen_w, screen_h;
	SDL_GetRendererOutputSize(renderer, &screen_w, &screen_h);
	SDL_RenderSetLogicalSize(renderer, screen_w, screen_h);

	ScoreSettings scores(
		ScoringMethod::LAST_SURVIVOR_END,
		WinCriterion::NEVER,
		10,
		2
	);
    
    int player_num = 14;
    int per_team = 5;

	vector<int> colors;
	vector<int> teams;
	for(int i = 0; i < player_num; i++){
		colors.push_back(i);
		teams.push_back(i / per_team);
	}

	GameSettings settings(
		move(scores),
		(player_num - 1) / per_team + 1,
		move(teams),
		move(colors)
	);
	
	set<Upgrade::Type> allowed_upgrades({
		Upgrade::Type::DEATH_RAY
	});

	Game game(
		MazeGeneration::EXPAND_TREE,
		settings.scores,
		allowed_upgrades,
		settings.teams,
		settings.team_num
	);
	
	map<PlayerInterface*, unique_ptr<Controller>> controllers;
	controllers.insert(make_pair(
		&game.get_player_interface(0),
		make_unique<KeyController>(KeySet({
			.left=SDL_SCANCODE_LEFT,
			.right=SDL_SCANCODE_RIGHT,
			.forward=SDL_SCANCODE_UP,
			.back=SDL_SCANCODE_DOWN,
			.shoot=SDL_SCANCODE_SPACE,
		}))
	));
	controllers.insert(make_pair(
		&game.get_player_interface(1),
		make_unique<KeyController>(KeySet({
			.left=SDL_SCANCODE_A,
			.right=SDL_SCANCODE_D,
			.forward=SDL_SCANCODE_W,
			.back=SDL_SCANCODE_S,
			.shoot=SDL_SCANCODE_TAB,
		}))
	));
	for(int i = 2; i < player_num; i++) game.get_player_interface(i).set_active(false);
	
	GameGui gui(
		&game,
		&game,
		settings,
		move(controllers)
	);

	mainloop(gui, renderer);
	
	return (int)StatusCode::SUCCESS;
}