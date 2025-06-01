#include "main_menu.h"

#include "../utils/colors.h"

#define PLAYERS_WIDTH_RATIO 0.25
#define CONNECTION_HEIGHT_RATIO 0.2

MainMenu::MainMenu(
    int screen_width, int screen_height,
	TextCompleter& name_completer,
	KeySetManager& key_manager
) :
    screen_width(screen_width), screen_height(screen_height),
    allow_ready([&](){  // Allow ready
            for(auto& keyset: players->get_keys()){
                if(keyset.undefined()) return false;
            }
            return true;
	}) {

    SDL_Rect rect;

	rect.h = screen_height;
	rect.y = 0;
	rect.w = screen_width * PLAYERS_WIDTH_RATIO;
	rect.x = screen_width - rect.w;
	
	players = make_unique<PlayersMenu>(rect, name_completer, key_manager);
	view_manager.add_view(players.get());

	rect.y = rect.x = 0;
	rect.w = screen_width - rect.w;
	rect.h = screen_height * CONNECTION_HEIGHT_RATIO;
	startup = make_unique<GameStartupMenu>(rect, allow_ready);
	view_manager.add_view(startup.get());
}
MainMenu::~MainMenu(){
	players->detach_settings();
}

void MainMenu::sync_display(){
	auto new_creator = startup->get_creator();
    if(game_creator != new_creator){
        if(game_creator != nullptr){
            players->detach_settings();
        }
        
        game_creator = new_creator;
        
        if(game_creator != nullptr){
            players->attach_settings(
                game_creator->get_view(),
                game_creator->get_manipulator()
            );
        }
    }
}

bool MainMenu::step(){
	sync_display();

    view_manager.step();

    return false;
}
bool MainMenu::handle_event(const SDL_Event& event){
	sync_display();

    bool exit_key = event.type == SDL_KEYDOWN && event.key.keysym.sym == SDLK_ESCAPE;
    
    if(view_manager.handle_event(event)) return false;
    
    return exit_key;
}
void MainMenu::draw(SDL_Renderer* renderer){
	sync_display();

    SDL_SetRenderDrawColor(renderer, bg_color.r, bg_color.g, bg_color.b, bg_color.a);
    SDL_RenderClear(renderer);
    
    view_manager.draw(renderer);
}
