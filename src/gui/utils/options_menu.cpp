#include "options_menu.h"

#include "colors.h"

OptionButton::OptionButton(
	const SDL_Rect& rect,
	int option,
	Msg&& msg,
	const SDL_Color& pressed, const SDL_Color& released, const SDL_Color& inactive,
	OptionsMenu& menu
) : Button(rect, true),
	option(option),
	msg(std::move(msg)), texture(nullptr),
	pressed(pressed), released(released), inactive(inactive),
	menu(menu) {}
	

void OptionButton::draw_text(SDL_Renderer* renderer, SDL_Color color){
	if(texture.get() == nullptr){
		texture = make_unique<Texture>(
			renderer,
			SDL_PIXELFORMAT_RGBA8888, SDL_TEXTUREACCESS_TARGET,
			get_rect().w, get_rect().h
		);
		
		texture->do_with_texture(renderer, [&](){
			SDL_SetRenderDrawColor(renderer, 255, 255, 255, 0);
			SDL_RenderClear(renderer);
			
			msg.render_centered(get_rect().w / 2, get_rect().h / 2, Alignment::CENTER);
		});	
	}
	
	fill_back(renderer, clear_color);
	
	SDL_SetTextureColorMod(texture->get(), color.r, color.g, color.b);
	SDL_SetTextureAlphaMod(texture->get(), color.a);
	
	SDL_RenderCopy(renderer, texture->get(), NULL, NULL);
}

void OptionButton::draw_pressed(SDL_Renderer* renderer){
	draw_text(renderer, pressed);
}

void OptionButton::draw_released(SDL_Renderer* renderer){
	draw_text(renderer, released);
}

void OptionButton::draw_inactive(SDL_Renderer* renderer){
	draw_text(renderer, inactive);
}

void OptionButton::on_pressed(){
	menu.set_option(option);
}

OptionsMenu::OptionsMenu(
	const SDL_Rect& rect,
	vector<string>&& texts,
	double follow_speed,
	const SDL_Color& pressed, const SDL_Color& released, const SDL_Color& inactive,
	Font&& font
) : SubView(rect, true),
	texts(std::move(texts)),
	follow_speed(follow_speed),
	pressed(pressed), released(released), inactive(inactive),
	font(std::move(font)),
	active(true) {}

void OptionsMenu::init(SDL_Renderer* renderer){
	if(buttons.size()) return;
	
	vector<Msg> msgs;

	for(const auto& text: texts){
		msgs.push_back(Msg(text.c_str(), {255, 255, 255, 255}, font, renderer));
	}
	
	auto rects = get_locations(msgs);
	
	for(int i = 0; i < msgs.size(); i++){
		buttons.push_back(make_unique<OptionButton>(
			rects[i], i,
			std::move(msgs[i]), pressed, released, inactive,
			*this
		));
		
		buttons.back()->set_active(active);
		manager.add_view(buttons.back().get());
	}
	
	rect = buttons[get_option()]->get_rect();
}

bool OptionsMenu::on_event(const SDL_Event& event){
	return manager.handle_event(event);
}

void OptionsMenu::draw_content(SDL_Renderer* renderer){
	init(renderer);
	
	fill_back(renderer, clear_color);
	
	rect.x = follow(rect.x, buttons[get_option()]->get_rect().x, follow_speed);
	rect.y = follow(rect.y, buttons[get_option()]->get_rect().y, follow_speed);
	rect.w = follow(rect.w, buttons[get_option()]->get_rect().w, follow_speed);
	rect.h = follow(rect.h, buttons[get_option()]->get_rect().h, follow_speed);
	
	SDL_SetRenderDrawColor(renderer, line_color.r, line_color.g, line_color.b, line_color.a);
	SDL_RenderDrawRect(renderer, &rect);
	
	manager.draw(renderer);
}


void OptionsMenu::lose_focus(){
	manager.lose_focus();
}

void OptionsMenu::step(){
	manager.step();
}

void OptionsMenu::set_option(int opt){
	on_set(opt);
}

void OptionsMenu::set_active(bool is_active){
	active = is_active;
	for(auto& button: buttons) button->set_active(active);
}

VerticalOptionsMenu::VerticalOptionsMenu(
	const SDL_Rect& rect,
	vector<string>&& texts,
	double follow_speed,
	SDL_Color pressed, SDL_Color released, SDL_Color inactive,
	const TtfFont& font
) : OptionsMenu(
		{ .x = rect.x, .y = rect.y, .w = rect.w, .h = rect.h * (int)texts.size() },
		std::move(texts),
		follow_speed,
		pressed, released, inactive,
		Font(font, rect.h * 0.9)
	),
	option_height(rect.h) {}
	

vector<SDL_Rect> VerticalOptionsMenu::get_locations(const vector<Msg>& msgs){
	vector<SDL_Rect> locations;
	
	for(int i = 0; i < msgs.size(); i++){
		locations.push_back({
			.x = 0,
			.y = option_height * i,
			.w = get_rect().w,
			.h = option_height,
		});
	}
	
	return locations;
}

HorizontalOptionsMenu::HorizontalOptionsMenu(
	const SDL_Rect& rect,
	vector<string>&& texts, int x_margin,
	double follow_speed,
	SDL_Color pressed, SDL_Color released, SDL_Color inactive,
	const TtfFont& font
) : OptionsMenu(
		rect,
		std::move(texts),
		follow_speed,
		pressed, released, inactive,
		Font(font, rect.h * 0.9)
	),
	x_margin(x_margin) {}

vector<SDL_Rect> HorizontalOptionsMenu::get_locations(const vector<Msg>& msgs){
	SDL_Rect rect;
	rect.y = rect.x = 0;
	rect.h = get_rect().h;
	
	vector<SDL_Rect> locations;
	
	for(const auto& msg: msgs){
		rect.w = 2 * x_margin + msg.get_width();
		locations.push_back(rect);
		rect.x += rect.w;
	}
	
	return locations;
}
