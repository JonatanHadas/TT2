#include "main_menu.h"

#include "../utils/colors.h"

#define PLAYERS_WIDTH_RATIO 0.25
#define CONNECTION_HEIGHT_RATIO 0.2

MainMenu::MainMenu(
    int screen_width, int screen_height,
	TextCompleter& name_completer,
    TextCompleter& host_completer,
	KeySetManager& key_manager
) :
    screen_width(screen_width), screen_height(screen_height),
    name_completer(name_completer),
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

	settings_rect.x = 0;
	settings_rect.y = screen_height * CONNECTION_HEIGHT_RATIO;
	settings_rect.w = screen_width - rect.w;
	settings_rect.h = screen_height - settings_rect.y;
	
	rect.y = rect.x = 0;
	rect.w = settings_rect.w;
	rect.h = settings_rect.y;
	startup = make_unique<GameStartupMenu>(rect, allow_ready, host_completer);
	view_manager.add_view(startup.get());
}
MainMenu::~MainMenu(){
	settings_menu = nullptr;
	players->detach_settings();
    game_creator = nullptr;
}

void MainMenu::sync_display(){
	auto new_creator = startup->get_creator();
    if(game_creator != new_creator){
        if(game_creator != nullptr){
            game_creator->get_observer_hub()->remove_observer(this);
            players->detach_settings();
        }
		if(settings_menu.get() != nullptr){
			view_manager.remove_view(settings_menu.get());
			settings_menu = nullptr;
		}
        
        game_creator = new_creator;
        
        if(game_creator != nullptr){
            game_creator->get_observer_hub()->add_observer(this);
            
            players->attach_settings(
                game_creator->get_view(),
                game_creator->get_manipulator()
            );

			settings_menu = make_unique<GameSettingsMenus>(
				settings_rect,
				*game_creator,
				allow_ready,
				name_completer
			);
			view_manager.add_view(settings_menu.get());
        }
    }
    
    if(game != nullptr && game_gui == nullptr){
		map<PlayerInterface*, unique_ptr<Controller>> controllers;
		
		vector<KeySet> keys = players->get_keys();
		for(int i = 0; i < keys.size(); i++){
			controllers[game->get_interfaces()[i]] = make_unique<KeyController>(keys[i]);
		}
        
		game_gui = make_unique<GameGui>(
			game->get_view(),
			game->get_advancer(),
            game->get_listener_hub(),
			game_creator->get_view()->get_settings(),
			std::move(controllers)
		);
    }
}

bool MainMenu::step(){
	sync_display();
    
    if(game_gui != nullptr){
        if(game == nullptr) return false;
        
        if(game_gui->step()){
            score_board = game_gui->get_score_board();
            game_gui = nullptr;
            game = nullptr;
        }
        
        return false;
    }
    
    if(game_creator != nullptr) game_creator->update();
    
    if(score_board != nullptr){
        if(score_board->step()) score_board = nullptr;
        
        return false;
    }

    view_manager.step();

    return false;
}
bool MainMenu::handle_event(const SDL_Event& event){
	sync_display();

    bool exit_key = event.type == SDL_KEYDOWN && event.key.keysym.sym == SDLK_ESCAPE;
    
    if(game_gui != nullptr){
        if(game == nullptr) return exit_key;
        
        if(exit_key){
            game_gui = nullptr;
            game = nullptr;
            startup->set_creator(nullptr);
        }
        else if(game_gui->handle_event(event)){
            score_board = game_gui->get_score_board();
            game_gui = nullptr;
            game = nullptr;
        }
        return false;
    }
    if(score_board != nullptr){
        if(score_board->handle_event(event)) score_board = nullptr;
        return false;
    }
    
    if(view_manager.handle_event(event)) return false;
    
    return exit_key;
}
void MainMenu::draw(SDL_Renderer* renderer){
	sync_display();
    
    if(game_gui != nullptr){
        game_gui->draw(renderer);
        return;
    }
    if(score_board != nullptr){
        score_board->draw(renderer);
        return;
    }

    SDL_SetRenderDrawColor(renderer, bg_color.r, bg_color.g, bg_color.b, bg_color.a);
    SDL_RenderClear(renderer);
    
    view_manager.draw(renderer);
}

void MainMenu::on_game_started(){
    game = game_creator->create_game();
    game_gui = nullptr;
}