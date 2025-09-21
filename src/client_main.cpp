#include <iostream>
#include <SDL.h>
#include <SDL_image.h>
#include <SDL_ttf.h>
#include <SDL_mixer.h>

#include "gui/menu/main_menu.h"
#include "gui/gui.h"
#include "gui/utils/sounds.h"
#include "gui/utils/images.h"
#include "gui/utils/texts.h"
#include "gui/controls/keyset.h"
#include "utils/text_completer.h"

using namespace std;

SDL_Window*  screen;
SDL_Renderer* renderer;

enum class StatusCode: int{
    SUCCESS = 0x0,
    INIT_SDL = 0x40,
    INIT_IMG = 0x41,
    INIT_TTF = 0x42,
    INIT_MIX = 0x43,
    LOAD_FONTS = 0x50,
    LOAD_IMAGES = 0x51,
    LOAD_SOUNDS = 0x52,
    OPEN_WINDOW = 0x60,
    OPEN_RENDERER = 0x61,
    INIT_ENET = 0x70,
};

void close_rend(){
	SDL_DestroyRenderer(renderer);
}
void close_window(){
	SDL_DestroyWindow(screen);
}

int main(int argc, char** argv){
	if(enet_initialize() != 0){
		cerr << "Error while initializing enet" << endl;
		return (int)StatusCode::INIT_ENET;
	}
	atexit(enet_deinitialize);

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

	if(Mix_OpenAudio( 44100, MIX_DEFAULT_FORMAT, SOUND_CHANNELS, 2048 ) < 0){
		cerr << "Error initializing SDL_mixer:" << endl << Mix_GetError() << endl;
        return (int)StatusCode::INIT_MIX;
	}
	atexit(Mix_Quit);
    
    if(!load_fonts()){
		cerr << "Error while loading fonts" << endl << SDL_GetError() << TTF_GetError() << endl;
        return (int)StatusCode::LOAD_FONTS;
    }

    if(!load_sounds()){
		cerr << "Error while loading sounds" << endl << SDL_GetError() << Mix_GetError() << endl;
        return (int)StatusCode::LOAD_SOUNDS;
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

	KeySetManager key_manager("keys");
	
	TextCompleter name_completer("names");
	TextCompleter host_completer("hosts");

	int screen_w, screen_h;
	SDL_GetRendererOutputSize(renderer, &screen_w, &screen_h);
	SDL_RenderSetLogicalSize(renderer, screen_w, screen_h);

	MainMenu gui(
        screen_w, screen_h,
        name_completer,
        host_completer,
        key_manager
    );

	mainloop(gui, renderer);
	
	return (int)StatusCode::SUCCESS;
}