#include "texts.h"

#include <map>

#define FONT_PATH "data/fonts/arial.ttf"

Font::Font(int size) :
    font(TTF_OpenFont(FONT_PATH, size)) {}

Font::~Font(){
    if(font != nullptr){
        TTF_CloseFont(font);
    }
}

Font::Font(Font&& instance) : font(instance.font){
    instance.font = nullptr;
}
Font& Font::operator=(Font&& instance){
    font = instance.font;
    instance.font = nullptr;
    
    return *this;
}

TTF_Font* Font::get() const{
    return font;
}

map<int, unique_ptr<Font>>& get_fonts(){
    static map<int, unique_ptr<Font>> fonts;
    return fonts;
}

void clear_fonts(){
	for(auto& [size, font]: get_fonts()){
        font = nullptr;
    }
}

bool load_fonts(){
	atexit(clear_fonts);
	for(auto& [size, font]: get_fonts()){
        font = make_unique<Font>(size);
        if(font == nullptr || font->get() == nullptr){
            return false;
        }
    }
	return true;
}

const unique_ptr<Font>& register_font(int size){
    if(get_fonts().count(size) == 0) get_fonts().insert({size, nullptr});
    return get_fonts()[size];
}

Msg::Msg(const string& text, const SDL_Color& color, const Font& font, SDL_Renderer* renderer)
    : renderer(renderer) {
	renderer;
	SDL_Surface* surf = TTF_RenderUTF8_Blended( font.get(), text.empty() ? " " : text.c_str(), color);
	if(surf == nullptr){img = nullptr; w = -1; h = -1;}
	else{
		img = make_unique<Texture>(renderer, surf);
		if(img->get() == nullptr){w = -1; h = -1;}
		else{ w = surf->w; h = surf->h;}
		SDL_SetTextureAlphaMod(img->get(), color.a);
		SDL_FreeSurface(surf);
	}
}

void Msg::render_centered(int x, int y, Alignment alignment, int new_h){
	SDL_Rect dst;
    if(new_h == 0){
        dst.h = h;
        dst.w = w;
    }
    else{
        dst.h = new_h;
        dst.w = w * new_h / h;
    }

	switch(alignment){
	case Alignment::RIGHT:
		dst.x = x - dst.w;
		break;
	case Alignment::LEFT:
		dst.x = x;
		break;
	case Alignment::CENTER:
		dst.x = x - dst.w/2;
		break;
	}
	dst.y = y - dst.h/2;
	SDL_RenderCopy(renderer, img->get(), nullptr, &dst);
}

bool Msg::exists(){
	return img != nullptr && img->get() != nullptr;
}
