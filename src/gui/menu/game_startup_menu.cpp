#include "game_startup_menu.h"

#include "menu_common.h"

#include "../../game/setup/local_game_creator.h"

#include "../utils/colors.h"

const auto& DING_LOW = register_sound("ding_low", 0.05);
const auto& DING_HIGH = register_sound("ding_high", 0.05);

SimpleButton::SimpleButton(const SDL_Rect& rect, string text, const Font& font) : Button(rect, false),
    text(text), font(font) {}

void SimpleButton::draw_button(SDL_Renderer* renderer, const SDL_Color& color){
	fill_back(renderer, color);
	draw_frame(renderer, line_color);
	
	if(label == nullptr) label = make_unique<Msg>(
		text,
		text_color,
		font,
		renderer
	);
	
	label->render_centered(get_rect().w / 2, get_rect().h / 2, Alignment::CENTER, get_rect().w * 0.9);
}

void SimpleButton::draw_pressed(SDL_Renderer* renderer){
	draw_button(renderer, active_color);
}

void SimpleButton::draw_released(SDL_Renderer* renderer){
	draw_button(renderer, bg_color);
}

void SimpleButton::draw_inactive(SDL_Renderer* renderer){
	draw_button(renderer, bg_color);
}

LocalGameButton::LocalGameButton(const SDL_Rect& rect, const Font& font, GameStartupMenu& menu) :
	SimpleButton(rect, "Create Game", font), menu(menu) {}

void LocalGameButton::on_pressed(){
	CLICK_SOUND->play();
	menu.set_creator(make_shared<LocalGameCreator>());
}

LeaveGameButton::LeaveGameButton(const SDL_Rect& rect, const Font& font, GameStartupMenu& menu) :
	SimpleButton(rect, "Leave", font), menu(menu) {}

void LeaveGameButton::on_pressed(){
	CLICK_SOUND->play();
	menu.set_creator(nullptr);
}

StartButton::StartButton(
	const SDL_Rect& rect,
    const Font& font,
	GameSettingsView* view,
	GameSettingsManipulator* manipulator,
	function<bool()> allow_ready,
	function<int()> get_countdown
) : Button(rect, false),
    font(font),
	view(view), manipulator(manipulator),
	allow_ready(allow_ready),
	get_countdown(get_countdown) {}

void StartButton::draw_button(SDL_Renderer* renderer, const SDL_Color& color){
	fill_back(renderer, color);
	draw_frame(renderer, line_color);

	if(start.get() == nullptr) start = make_unique<Msg>(
		"Start",
		text_color,
		font,
		renderer
	);

	if(waiting.get() == nullptr) waiting = make_unique<Msg>(
		"Waiting",
		text_color,
		font,
		renderer
	);
	
	for(int i = 0; i < COUNTDOWN_LENGTH; i++){
		if(countdown[i].get() == nullptr) countdown[i] = make_unique<Msg>(
			to_string(i + 1).c_str(),
			text_color,
			font,
			renderer
		);
	}
	
	Msg* msg;
	if(view->is_counting_down()) msg = countdown[get_countdown()].get();
	else if(view->am_i_host() && allow_ready()) msg = (view->get_settings().teams.size() == view->get_ready().size() ? start : waiting).get();
	else msg = waiting.get();
	
	msg->render_centered(get_rect().w / 2, get_rect().h / 2, Alignment::CENTER);
}

void StartButton::draw_pressed(SDL_Renderer* renderer){
	draw_button(renderer, active_color);
}

void StartButton::draw_released(SDL_Renderer* renderer){
	draw_button(renderer, bg_color);
}

void StartButton::draw_inactive(SDL_Renderer* renderer){
	draw_button(renderer, bg_color);
}

void StartButton::on_pressed(){
	CLICK_SOUND->play();
	if(view->am_i_host()){
		if(view->get_settings().teams.size() == view->get_ready().size()) manipulator->start_countdown();
	}
}

#define SECOND_LENGTH 60


#define HOST_X 0.02
#define HOST_Y 0.1
#define HOST_W 0.96
#define HOST_H 0.2
#define HOST_MARGIN 0.02

#define ERROR_X 0.02
#define ERROR_Y 0.65

#define BUTTON_Y 0.4
#define BUTTON_H 0.5
#define BUTTON_W 0.12

#define LOCAL_BUTTON_X 0.86
#define LEAVE_BUTTON_X 0.86
#define READY_BUTTON_X 0.02

#define FONT_HEIGHT 0.2

GameStartupMenu::GameStartupMenu(const SDL_Rect& rect, function<bool()> allow_ready) : SubView(rect, false),
	font(*MENU_FONT, rect.h * FONT_HEIGHT), allow_ready(allow_ready) {
	SDL_Rect button_rect;
	button_rect.w = rect.w * BUTTON_W;
	button_rect.h = rect.h * BUTTON_H;
	button_rect.y = rect.h * BUTTON_Y;
    
	button_rect.x = rect.w * LOCAL_BUTTON_X;
	local_game = make_unique<LocalGameButton>(button_rect, font, *this);
	view_manager.add_view(local_game.get());

	button_rect.x = rect.w * LOCAL_BUTTON_X;
	leave_game = make_unique<LeaveGameButton>(button_rect, font, *this);
}

void GameStartupMenu::sync_display(){
	if(game_creator.get() == nullptr){
		if(start.get() != nullptr){
			view_manager.remove_view(start.get());
			start = nullptr;
			
			view_manager.remove_view(leave_game.get());
			view_manager.add_view(local_game.get());
		}
	}
	else if(start.get() == nullptr){
		SDL_Rect rect;
		rect.w = get_rect().w * BUTTON_W;
		rect.h = get_rect().h * BUTTON_H;
		rect.x = get_rect().w * READY_BUTTON_X;
		rect.y = get_rect().h * BUTTON_Y;
		
		start = make_unique<StartButton>(
			rect, font,
			game_creator->get_view(),
			game_creator->get_manipulator(),
			allow_ready,
			[&](){ return countdown / SECOND_LENGTH; }
		);
		view_manager.add_view(start.get());
		
		view_manager.add_view(leave_game.get());
		view_manager.remove_view(local_game.get());	
	}
	
	if(start.get() != nullptr) start->set_active(
		allow_ready() &&
		game_creator->get_view()->am_i_host() &&
		game_creator->get_view()->get_settings().teams.size() == game_creator->get_view()->get_ready().size()
	);
}

void GameStartupMenu::draw_content(SDL_Renderer* renderer){
	sync_display();
	
	fill_back(renderer, bg_color);
	draw_frame(renderer, line_color);
	
	view_manager.draw(renderer);
}

bool GameStartupMenu::on_event(const SDL_Event& event){
	sync_display();
	
	return view_manager.handle_event(event);
}

shared_ptr<GameCreator> GameStartupMenu::get_creator(){
	return game_creator;
}

void GameStartupMenu::set_creator(shared_ptr<GameCreator> creator){
	game_creator = creator;
}

void GameStartupMenu::lose_focus(){
	sync_display();
	
	view_manager.lose_focus();
}

void GameStartupMenu::step(){
	if(game_creator.get() == nullptr || !game_creator->get_view()->is_counting_down()){
		countdown = -1;
	}
	else if(countdown == -1){
		DING_LOW->play();
		countdown = SECOND_LENGTH * COUNTDOWN_LENGTH - 1;
	}
	else if(countdown > 0){
		if(countdown % SECOND_LENGTH == 0){
			DING_LOW->play();
		}
		countdown--;
	}
	else{
		DING_HIGH->play();
		game_creator->get_manipulator()->start_game();
	}
	
	sync_display();
	
	view_manager.step();
}
