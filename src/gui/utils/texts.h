#ifndef _TEXTS_H
#define _TEXTS_H

#include <memory>
#include <string>

#include "SDL.h"
#include "SDL_ttf.h"

#include "utils.h"

using namespace std;

enum class Alignment{
	LEFT,
    RIGHT,
    CENTER
};

class Font{
    TTF_Font* font;
public:
    explicit Font(int size);
    ~Font();
    
    Font(Font&& font);
    Font& operator=(Font&& font);
    
    TTF_Font* get() const;
};

const unique_ptr<Font>& register_font(int size);

bool load_fonts();

class Msg{
	unique_ptr<Texture> img;
	SDL_Renderer* renderer;
	int w,h;
public:
	Msg(const string& text, const SDL_Color& color, const Font& type, SDL_Renderer* renderer);
	void render_centered(int x, int y, Alignment a, int h = 0);
	bool exists();
};

#endif