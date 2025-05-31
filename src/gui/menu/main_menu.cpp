#include "main_menu.h"

#include "../utils/colors.h"

MainMenu::MainMenu(
    int screen_width, int screen_height
) :
    screen_width(screen_width), screen_height(screen_height) {

}
MainMenu::~MainMenu(){
    
}

bool MainMenu::step(){
    return false;
}
bool MainMenu::handle_event(const SDL_Event& event){
    bool exit_key = event.type == SDL_KEYDOWN && event.key.keysym.sym == SDLK_ESCAPE;
    
    return exit_key;
}
void MainMenu::draw(SDL_Renderer* renderer){
    SDL_SetRenderDrawColor(renderer, bg_color.r, bg_color.g, bg_color.b, bg_color.a);
    SDL_RenderClear(renderer);
}
