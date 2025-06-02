#include "texts.h"

#include <map>

#define FONT_PATH "data/fonts/arial.ttf"

TtfFont::TtfFont(int size) :
    font(TTF_OpenFont(FONT_PATH, size)) {}

TtfFont::~TtfFont(){
    if(font != nullptr){
        TTF_CloseFont(font);
    }
}

TtfFont::TtfFont(TtfFont&& instance) : font(instance.font){
    instance.font = nullptr;
}
TtfFont& TtfFont::operator=(TtfFont&& instance){
    font = instance.font;
    instance.font = nullptr;
    
    return *this;
}

TTF_Font* TtfFont::get() const{
    return font;
}

map<int, unique_ptr<TtfFont>>& get_fonts(){
    static map<int, unique_ptr<TtfFont>> fonts;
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
        font = make_unique<TtfFont>(size);
        if(font == nullptr || font->get() == nullptr){
            return false;
        }
    }
	return true;
}

const unique_ptr<TtfFont>& register_font(int size){
    if(get_fonts().count(size) == 0) get_fonts().insert({size, nullptr});
    return get_fonts()[size];
}


Font::Font(const TtfFont& font, int height) :
    font(font), height(height) {}


Msg::Msg(const string& text, const SDL_Color& color, const Font& font, SDL_Renderer* renderer)
    : renderer(renderer) {
	renderer;
	SDL_Surface* surf = TTF_RenderUTF8_Blended( font.font.get(), text.empty() ? " " : text.c_str(), color);
	if(surf == nullptr){img = nullptr; w = -1; h = -1;}
	else{
		img = make_unique<Texture>(renderer, surf);
		if(img->get() == nullptr){w = -1; h = -1;}
		else{ w = surf->w; h = surf->h;}
		SDL_SetTextureAlphaMod(img->get(), color.a);
		SDL_FreeSurface(surf);
	}
    
    if(font.height != 0){
        w = w * font.height / h;
        h = font.height;
    }
}

void Msg::render_centered(int x, int y, Alignment alignment, int max_w) const{
	SDL_Rect dst;
    
    if(max_w > 0 && max_w < w){
        dst.w = max_w;
        dst.h = h * max_w / w;
    }
    else{
        dst.w = w;
        dst.h = h;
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

int Msg::get_width() const{
    return w;
}
