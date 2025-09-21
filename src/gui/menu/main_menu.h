#ifndef _MAIN_MENU_H
#define _MAIN_MENU_H

#include "SDL.h"

#include "game_startup_menu.h"
#include "players_menu.h"
#include "game_settings_menu.h"

#include "../gui.h"
#include "../utils/subview_manager.h"
#include "../game/game_gui.h"

class MainMenu : public Gui, public GameSettingsObserver{
    int screen_width, screen_height;
    
    SDL_Rect settings_rect;
    
    SubViewManager view_manager;
    
    unique_ptr<PlayersMenu> players;
	unique_ptr<GameSettingsMenus> settings_menu;
	unique_ptr<GameStartupMenu> startup;

	shared_ptr<GameCreator> game_creator;
    unique_ptr<CreatedGame> game;

	unique_ptr<GameGui> game_gui;
    unique_ptr<ScoreBoard> score_board;

	TextCompleter& name_completer;

	function<bool()> allow_ready;

	void sync_display();
public:
    MainMenu(
        int screen_width, int screen_height,
        TextCompleter& name_completer,
        TextCompleter& host_completer,
        KeySetManager& key_manager
    );
    ~MainMenu();
    
	bool step();
	bool handle_event(const SDL_Event& event);
	void draw(SDL_Renderer* renderer);
    
    void on_game_started();
};

#endif
