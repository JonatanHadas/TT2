#ifndef _MAIN_MENU_H
#define _MAIN_MENU_H

#include "SDL.h"

#include "../gui.h"

class MainMenu : public Gui{
    int screen_width, screen_height;
public:
    MainMenu(
        int screen_width, int screen_height
    );
    ~MainMenu();
    
	bool step();
	bool handle_event(const SDL_Event& event);
	void draw(SDL_Renderer* renderer);
};

#endif
