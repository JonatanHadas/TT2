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

class TtfFont{
    TTF_Font* font;
public:
    explicit TtfFont(int size);
    ~TtfFont();
    
    TtfFont(TtfFont&& font);
    TtfFont& operator=(TtfFont&& font);
    
    TTF_Font* get() const;
};

class Font{
public:
    const TtfFont& font;
    const int height;

    Font(const TtfFont& font, int height);
};

const unique_ptr<TtfFont>& register_font(int size);

bool load_fonts();

class Msg{
	unique_ptr<Texture> img;
	SDL_Renderer* renderer;
	int w,h;
public:
	Msg(const string& text, const SDL_Color& color, const Font& type, SDL_Renderer* renderer);
	void render_centered(int x, int y, Alignment a, int max_w = 0) const;
	bool exists();
    int get_width() const;
};

#endif