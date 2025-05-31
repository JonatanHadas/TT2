#ifndef _MAIN_MENU_H
#define _MAIN_MENU_H

#include "SDL.h"

#include "../gui.h"

#include "../utils/subview_manager.h"

#include "players_menu.h"

class MainMenu : public Gui{
    int screen_width, screen_height;
    
    SubViewManager view_manager;
    
    unique_ptr<PlayersMenu> players;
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
