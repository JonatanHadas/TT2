#ifndef _MAIN_MENU_H
#define _MAIN_MENU_H

#include "SDL.h"

#include "../gui.h"

#include "../utils/subview_manager.h"

#include "players_menu.h"
#include "game_startup_menu.h"
#include "game_settings_menu.h"

class MainMenu : public Gui{
    int screen_width, screen_height;
    
    SDL_Rect settings_rect;
    
    SubViewManager view_manager;
    
    unique_ptr<PlayersMenu> players;
	unique_ptr<GameSettingsMenus> settings_menu;
	unique_ptr<GameStartupMenu> startup;

	shared_ptr<GameCreator> game_creator;

	TextCompleter& name_completer;

	function<bool()> allow_ready;

	void sync_display();
public:
    MainMenu(
        int screen_width, int screen_height,
        TextCompleter& name_completer,
        KeySetManager& key_manager
    );
    ~MainMenu();
    
	bool step();
	bool handle_event(const SDL_Event& event);
	void draw(SDL_Renderer* renderer);
};

#endif
