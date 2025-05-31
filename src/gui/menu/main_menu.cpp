#include "main_menu.h"

#include "../utils/colors.h"

#define PLAYERS_WIDTH_RATIO 0.25

MainMenu::MainMenu(
    int screen_width, int screen_height,
	TextCompleter& name_completer,
	KeySetManager& key_manager
) :
    screen_width(screen_width), screen_height(screen_height) {

    SDL_Rect rect;

	rect.h = screen_height;
	rect.y = 0;
	rect.w = screen_width * PLAYERS_WIDTH_RATIO;
	rect.x = screen_width - rect.w;
	
	players = make_unique<PlayersMenu>(rect, name_completer, key_manager);
	view_manager.add_view(players.get());
}
MainMenu::~MainMenu(){
	players->detach_settings();
}

bool MainMenu::step(){
    view_manager.step();

    return false;
}
bool MainMenu::handle_event(const SDL_Event& event){
    bool exit_key = event.type == SDL_KEYDOWN && event.key.keysym.sym == SDLK_ESCAPE;
    
    if(view_manager.handle_event(event)) return false;
    
    return exit_key;
}
void MainMenu::draw(SDL_Renderer* renderer){
    SDL_SetRenderDrawColor(renderer, bg_color.r, bg_color.g, bg_color.b, bg_color.a);
    SDL_RenderClear(renderer);
    
    view_manager.draw(renderer);
}
