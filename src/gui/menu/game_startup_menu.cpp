#include "game_startup_menu.h"

#include "menu_common.h"

#include "../../game/setup/local_game_creator.h"
#include "../../game/setup/remote_game_creator.h"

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

static const int SECOND_LENGTH = 60;

static const int CONNECTION_TIMEOUT = 3*SECOND_LENGTH;
static const int CONNECTION_TEXT_INTERVAL = 20;

static const double CONNECTION_FOLLOW_SPEED = 3;

ConnectionState::ConnectionState(const Font& font, int text_x, int text_y) :
    font(font),
	text_x(text_x), text_y(text_y),
	has_error(false) {}

void ConnectionState::connect(const string& hostname){
	clear_error();
	
	client = connect_client(hostname);
	if(client == nullptr){
		set_error("Could not resolve host");
		return;
	}
	
	counter = CONNECTION_TIMEOUT;
}

bool ConnectionState::is_active(){
	return client.get() != nullptr && client->is_open();
}

bool ConnectionState::is_connected(){
	return client.get() != nullptr && client->is_connected();
}

const vector<string> CONNECTING_MSGS({
    "Connecting.",
    "Connecting..",
    "Connecting..."
});

void ConnectionState::draw(SDL_Renderer* renderer){
	if(connecting_msgs.empty()) {
        for(const auto& text: CONNECTING_MSGS){
            connecting_msgs.push_back(Msg(
                text,
                text_color,
                font,
                renderer
            ));
        }
		
		connecting_x = -connecting_msgs.back().get_width();
	}
	
	if(error){
		if(error_msg != nullptr){
			exiting_error_x = error_x;
			exiting_error = std::move(error_msg);
		}
		
		error_msg = make_unique<Msg>(
			error->c_str(),
			SDL_Color({128, 0, 0, 255}),
			font,
			renderer
		);
		
		error_x = -error_msg->get_width();
		
		error = nullopt;
	}
	
	if(!has_error){
		exiting_error_x = error_x;
		exiting_error = std::move(error_msg);
		
		error_msg = nullptr;
	}
	
	if(error_msg != nullptr) error_msg->render_centered(error_x, text_y, Alignment::LEFT);
	if(exiting_error != nullptr) exiting_error->render_centered(exiting_error_x, text_y, Alignment::LEFT);
	if(connecting_msgs.size()) {
        int index = (CONNECTION_TIMEOUT - counter) / CONNECTION_TEXT_INTERVAL;
        connecting_msgs[index % connecting_msgs.size()].render_centered(connecting_x, text_y, Alignment::LEFT);
    }
}

void ConnectionState::step() {
	ReceivedMsg msg;
	bool idle;
	while(is_active() && !is_connected() && !idle) client->recv(0, msg, idle);
	
	if(is_active() && !is_connected()){
		if(counter) counter--;
		else{
			set_error("Connection timed out");
			client = nullptr;
		}
	}
	
	if(client.get() != nullptr && !is_active()) {
		set_error("Could not connect");
		client = nullptr;
	}
	
	if(exiting_error != nullptr) exiting_error_x = follow(
		exiting_error_x,
		-exiting_error->get_width(),
		CONNECTION_FOLLOW_SPEED
	);
	
	if(error_msg != nullptr) error_x = follow(
		error_x,
		has_error ? text_x : -error_msg->get_width(),
		CONNECTION_FOLLOW_SPEED
	);
	
	if(connecting_msgs.size()) connecting_x = follow(
		connecting_x,
		is_active() && !is_connected() ? text_x : -connecting_msgs.back().get_width(),
		CONNECTION_FOLLOW_SPEED
	);
}

void ConnectionState::set_error(const string& message){
	error = make_optional<string>(message);
	has_error = true;
}

void ConnectionState::clear_error(){
	has_error = false;
}

unique_ptr<Client>&& ConnectionState::get_client(){
	return std::move(client);
}

HostTextBox::HostTextBox(
	const SDL_Rect& rect, int margin,
	TextCompleter& completer,
	ConnectionState& connection
) : TextBox(
		rect, false,
		*MENU_FONT,
		margin,
		text_color, text_completion_color,
		completer
	),
	connection(connection) {}

void HostTextBox::draw_back(SDL_Renderer* renderer, bool typing){
	fill_back(renderer, typing ? active_color : bg_color);
	draw_frame(renderer, line_color);
}

void HostTextBox::on_set(const string& text){
	CLICK_SOUND->play();
	connection.connect(text);
	if(connection.is_active()){
		set_active(false);
		add_last_as_suggestion();
	}
}

void HostTextBox::on_active(){
	CLICK_SOUND->play();
}

string HostTextBox::get_default_text(){
	return "Enter host name";
}

static const double HOST_X = 0.02;
static const double HOST_Y = 0.1;
static const double HOST_W = 0.96;
static const double HOST_H = 0.2;
static const double HOST_MARGIN = 0.02;

static const double ERROR_X = 0.02;
static const double ERROR_Y = 0.65;

static const double BUTTON_Y = 0.4;
static const double BUTTON_H = 0.5;
static const double BUTTON_W = 0.12;

static const double LOCAL_BUTTON_X = 0.86;
static const double LEAVE_BUTTON_X = 0.86;
static const double READY_BUTTON_X = 0.02;

static const double FONT_HEIGHT = 0.2;

GameStartupMenu::GameStartupMenu(const SDL_Rect& rect, function<bool()> allow_ready, TextCompleter& host_completer) : SubView(rect, false),
	font(*MENU_FONT, rect.h * FONT_HEIGHT), connection(font, rect.w * ERROR_X, rect.h * ERROR_Y), allow_ready(allow_ready) {
	SDL_Rect button_rect;
	button_rect.w = rect.w * BUTTON_W;
	button_rect.h = rect.h * BUTTON_H;
	button_rect.y = rect.h * BUTTON_Y;
    
	button_rect.x = rect.w * LOCAL_BUTTON_X;
	local_game = make_unique<LocalGameButton>(button_rect, font, *this);
	view_manager.add_view(local_game.get());

	button_rect.x = rect.w * LOCAL_BUTTON_X;
	leave_game = make_unique<LeaveGameButton>(button_rect, font, *this);

	button_rect.x = rect.w * HOST_X;
	button_rect.y = rect.h * HOST_Y;
	button_rect.w = rect.w * HOST_W;
	button_rect.h = rect.h * HOST_H;
	host_box = make_unique<HostTextBox>(
		button_rect, rect.w * HOST_MARGIN,
		host_completer,
		connection
		);
	view_manager.add_view(host_box.get());
}

void GameStartupMenu::sync_display(){
	if(connection.is_connected()){
		auto client = std::move(connection.get_client());
		
		set_creator(make_shared<RemoteGameCreator>(
			std::move(*client)
		));
	}

	if(game_creator != nullptr) connection.clear_error();
	host_box->set_active(game_creator == nullptr && !connection.is_active());

	if(game_creator == nullptr){
		if(start != nullptr){
			view_manager.remove_view(start.get());
			start = nullptr;
			
			view_manager.remove_view(leave_game.get());
			view_manager.add_view(local_game.get());
		}
	}
	else if(start == nullptr){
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
	
	if(start != nullptr) start->set_active(
		allow_ready() &&
		game_creator->get_view()->am_i_host() &&
		game_creator->get_view()->get_settings().teams.size() == game_creator->get_view()->get_ready().size()
	);
}

void GameStartupMenu::draw_content(SDL_Renderer* renderer){
	sync_display();
	
	fill_back(renderer, bg_color);
	draw_frame(renderer, line_color);
	
	connection.draw(renderer);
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
	connection.step();

	if(game_creator == nullptr || !game_creator->get_view()->is_counting_down()){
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
