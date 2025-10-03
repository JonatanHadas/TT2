#include "game_settings_menu.h"

#include "menu_common.h"

#include "../utils/colors.h"
#include "../utils/images.h"
#include "../utils/utils.h"

#include "../game/tank_images.h"
#include "../game/upgrade_images.h"

#include "../../utils/utils.h"

#define OPTION_FOLLOW_SPEED 3
#define TEXT_H 0.9

ScoringMethodMenu::ScoringMethodMenu(
	const SDL_Rect& rect, int x_margin,
	GameSettingsView* view, GameSettingsManipulator* manipulator
) : HorizontalOptionsMenu(
		rect,
		vector<string>({
			"Survive to the end",
			"Last survivor",
			"Team death",
            "Player death",
		}),
		x_margin,
		OPTION_FOLLOW_SPEED,
		line_color, text_color, text_color,
		*MENU_FONT
	),
	view(view), manipulator(manipulator) {}

void ScoringMethodMenu::on_set(int option){
	CLICK_SOUND->play();
	manipulator->set_scoring_method((ScoringMethod)option);
}

int ScoringMethodMenu::get_option(){
	return (int)(view->get_settings().scores.method);
}

WinCriterionMenu::WinCriterionMenu(
	const SDL_Rect& rect, int x_margin,
	GameSettingsView* view, GameSettingsManipulator* manipulator
) : HorizontalOptionsMenu(
		rect,
		vector<string>({
			"By score",
			"By round",
			"Never",
		}),
		x_margin,
		OPTION_FOLLOW_SPEED,
		line_color, text_color, text_color,
		*MENU_FONT
	),
	view(view), manipulator(manipulator) {}

void WinCriterionMenu::on_set(int option){
	CLICK_SOUND->play();
	manipulator->set_win_criterion((WinCriterion)option);
}

int WinCriterionMenu::get_option(){
	return (int)(view->get_settings().scores.criterion);
}

#define NUMBER_BUTTON_W 0.5
#define NUMBER_BUTTON_H 0.2

WinAmountButton::WinAmountButton(
	const SDL_Rect& rect,
	GameSettingsView* view, GameSettingsManipulator* manipulator
) : NumberButton(
		rect,
		rect.w * NUMBER_BUTTON_W, rect.h * NUMBER_BUTTON_H,
		*MENU_FONT,
		text_color, text_color,
		text_color, line_color, clear_color,
		0
	),
	view(view), manipulator(manipulator) {}

void WinAmountButton::on_set(int num){
	CLICK_SOUND->play();
	manipulator->set_win_amount(num);
}

int WinAmountButton::get_value(){
	return view->get_settings().scores.amount;
}

TieBreakButton::TieBreakButton(
	const SDL_Rect& rect,
	GameSettingsView* view, GameSettingsManipulator* manipulator
) : NumberButton(
		rect,
		rect.w * NUMBER_BUTTON_W, rect.h * NUMBER_BUTTON_H,
		*MENU_FONT,
		text_color, text_color,
		text_color, line_color, clear_color,
		0, 2
	),
	view(view), manipulator(manipulator) {}

void TieBreakButton::on_set(int num){
	CLICK_SOUND->play();
	manipulator->set_tie_break(num);
}

int TieBreakButton::get_value(){
	return view->get_settings().scores.tie_break_threshold;
}

UpgradeButton::UpgradeButton(
	const SDL_Rect& rect,
	Upgrade::Type upgrade,
	GameSettingsView* view, GameSettingsManipulator* manipulator
) : Button(rect, true),
	upgrade(upgrade),
	view(view), manipulator(manipulator) {}

void UpgradeButton::draw_upgrade(SDL_Renderer* renderer, bool pressed){
	SDL_SetRenderDrawColor(renderer, clear_color.r, clear_color.g, clear_color.b, clear_color.a);
	SDL_RenderClear(renderer);
    
    int brightness = pressed ? 192 : 255;
	bool active = view->get_settings().allowed_upgrades.count(upgrade);

    auto texture = UPGRADE_IMAGES.at(upgrade)->get();
	SDL_SetTextureAlphaMod(texture, active ? 255 : 128);
    SDL_SetTextureColorMod(texture, brightness, brightness, brightness);
	
	SDL_RenderCopy(renderer, texture, NULL, NULL);
}

void UpgradeButton::draw_pressed(SDL_Renderer* renderer){
	draw_upgrade(renderer, true);
}

void UpgradeButton::draw_released(SDL_Renderer* renderer){
	draw_upgrade(renderer, false);
}

void UpgradeButton::draw_inactive(SDL_Renderer* renderer){
	draw_upgrade(renderer, false);
}

void UpgradeButton::on_pressed(){
	CLICK_SOUND->play();
	manipulator->set_allowed_upgrade(upgrade, !view->get_settings().allowed_upgrades.count(upgrade));
}

#define SETTINGS_X 0.02
#define NUMBER_BOX_W 0.025
#define NUMBER_BOX_H 0.07

#define SCORING_LABEL_Y 0.075
#define SCORING_METHOD_Y 0.11
#define SCORING_METHOD_W 0.9
#define SCORING_METHOD_H 0.05
#define SCORING_METHOD_MARGIN 0.01

#define VICTORY_LABEL_Y 0.195
#define WIN_CRITERION_Y 0.23
#define WIN_CRITERION_W 0.5
#define WIN_CRITERION_H 0.05
#define WIN_CRITERION_MARGIN 0.01

#define SCORE_NUMBERS_LABEL_Y 0.315
#define SCORE_NUMBERS_Y 0.35

#define WIN_AMOUNT_X 0.05
#define TIE_BREAK_X 0.15

#define UPGRADE_SIZE 0.03
#define UPGRADE_INTERVAL 0.04
#define UPGRADE_LABEL_Y 0.495
#define UPGRADE_Y 0.545
#define UPGRADE_TABLE_W 8

#define LABEL_H 0.04

GameSettingsMenu::GameSettingsMenu(
	const SDL_Rect& rect,
	GameSettingsView* view, GameSettingsManipulator* manipulator
) : SubView(rect, false),
    font(*MENU_FONT, rect.h * LABEL_H),
	view(view), manipulator(manipulator),
	using_score_numbers(false) {
		
	SDL_Rect menu_rect;
	
	menu_rect.x = SETTINGS_X * rect.w;
	menu_rect.y = SCORING_METHOD_Y * rect.h;
	menu_rect.w = SCORING_METHOD_W * rect.w;
	menu_rect.h = SCORING_METHOD_H * rect.h;
		
	scoring_method = make_unique<ScoringMethodMenu>(
		menu_rect, SCORING_METHOD_MARGIN * rect.w,
		view, manipulator
	);
	view_manager.add_view(scoring_method.get());

	menu_rect.y = WIN_CRITERION_Y * rect.h;
	menu_rect.w = WIN_CRITERION_W * rect.w;
	menu_rect.h = WIN_CRITERION_H * rect.h;
		
	win_criterion = make_unique<WinCriterionMenu>(
		menu_rect, WIN_CRITERION_MARGIN * rect.w,
		view, manipulator
	);
	view_manager.add_view(win_criterion.get());
	
	menu_rect.w = rect.w * NUMBER_BOX_W;
	menu_rect.h = rect.h * NUMBER_BOX_H;
	menu_rect.x = rect.w * WIN_AMOUNT_X - (menu_rect.w / 2);
	menu_rect.y = rect.h * SCORE_NUMBERS_Y;
	
	win_amount_button = make_unique<WinAmountButton>(
		menu_rect,
		view, manipulator
	);

	menu_rect.x = rect.w * TIE_BREAK_X - (menu_rect.w / 2);
	
	tie_break_button = make_unique<TieBreakButton>(
		menu_rect,
		view, manipulator
	);
	
	menu_rect.h = menu_rect.w = rect.w * UPGRADE_SIZE;
	
	int dx = rect.w * UPGRADE_INTERVAL;
	int i = 0;
	for(auto entry: UPGRADE_IMAGES){
		menu_rect.x = rect.w * SETTINGS_X + dx * (i % UPGRADE_TABLE_W);
		menu_rect.y = rect.h * UPGRADE_Y + dx * (i / UPGRADE_TABLE_W);
		
		upgrades.push_back(make_unique<UpgradeButton>(menu_rect, entry.first, view, manipulator));
		view_manager.add_view(upgrades.back().get());
		
		i += 1;
	}
}

void GameSettingsMenu::sync_display(){
	win_criterion->set_active(view->am_i_host());
	win_amount_button->set_active(using_score_numbers && view->am_i_host());
	tie_break_button->set_active(using_score_numbers && view->am_i_host());
	
	for(auto& upgrade: upgrades){
		upgrade->set_active(view->am_i_host());
	}
	
	if(using_score_numbers && view->get_settings().scores.criterion == WinCriterion::NEVER){
		using_score_numbers = false;
		view_manager.remove_view(win_amount_button.get());
		view_manager.remove_view(tie_break_button.get());
	}
	else if(!using_score_numbers && view->get_settings().scores.criterion != WinCriterion::NEVER){
		using_score_numbers = true;
		view_manager.add_view(win_amount_button.get());
		view_manager.add_view(tie_break_button.get());
	}
}

bool GameSettingsMenu::on_event(const SDL_Event& event){
	sync_display();
	return view_manager.handle_event(event);
}

void GameSettingsMenu::draw_content(SDL_Renderer* renderer){
	sync_display();
	fill_back(renderer, bg_color);
	
	if(scoring_label.get() == nullptr) scoring_label = make_unique<Msg>(
		"Scory by:",
		text_color,
		font,
		renderer
	);
	if(victory_label.get() == nullptr) victory_label = make_unique<Msg>(
		"Victory:",
		text_color,
		font,
		renderer
	);
	if(score_label.get() == nullptr) score_label = make_unique<Msg>(
		"Score:",
		text_color,
		font,
		renderer
	);
	if(round_label.get() == nullptr) round_label = make_unique<Msg>(
		"Round:",
		text_color,
		font,
		renderer
	);
	if(tie_break_label.get() == nullptr) tie_break_label = make_unique<Msg>(
		"Tie break:",
		text_color,
		font,
		renderer
	);
	if(upgrade_label.get() == nullptr) upgrade_label = make_unique<Msg>(
		"Upgrades:",
		text_color,
		font,
		renderer
	);
	
	scoring_label->render_centered(get_rect().w * SETTINGS_X, get_rect().h * SCORING_LABEL_Y, Alignment::LEFT);
	
    victory_label->render_centered(get_rect().w * SETTINGS_X, get_rect().h * VICTORY_LABEL_Y, Alignment::LEFT);

	WinCriterion criterion = view->get_settings().scores.criterion;
	if(criterion == WinCriterion::BY_SCORE){
		score_label->render_centered(get_rect().w * WIN_AMOUNT_X, get_rect().h * SCORE_NUMBERS_LABEL_Y, Alignment::CENTER);
	}
	else if(criterion == WinCriterion::BY_ROUND){
		round_label->render_centered(get_rect().w * WIN_AMOUNT_X, get_rect().h * SCORE_NUMBERS_LABEL_Y, Alignment::CENTER);
	}

	if(criterion != WinCriterion::NEVER){
		tie_break_label->render_centered(get_rect().w * TIE_BREAK_X, get_rect().h * SCORE_NUMBERS_LABEL_Y, Alignment::CENTER);
	}

	upgrade_label->render_centered(get_rect().w * SETTINGS_X, get_rect().h * UPGRADE_LABEL_Y, Alignment::LEFT);
	
	view_manager.draw(renderer);
}

void GameSettingsMenu::lose_focus(){
	sync_display();
	view_manager.lose_focus();
}

void GameSettingsMenu::step(){
	sync_display();
	view_manager.step();
}

TeamChangeButton::TeamChangeButton(
	const SDL_Rect& rect,
	int increment,
	PlayerView& view
) : Button(rect, false),
	increment(increment),
	view(view) {}

void TeamChangeButton::draw_arrow(SDL_Renderer* renderer, const SDL_Color& color){
	SDL_SetRenderDrawColor(renderer, clear_color.r, clear_color.g, clear_color.b, clear_color.a);
	SDL_RenderClear(renderer);
	
	SDL_Vertex vertices[3] = {
		{
			.position = {
				.x = (float)(0.5 * get_rect().w),
				.y = (float)((1 + increment) / 2 * get_rect().h),
			},
			.color = color,
		},
		{
			.position = {
				.x = (float)(get_rect().w),
				.y = (float)((1 - increment) / 2 * get_rect().h),
			},
			.color = color,
		},
		{
			.position = {
				.x = 0.0f,
				.y = (float)((1 - increment) / 2 * get_rect().h),
			},
			.color = color,
		},
	};
	
	SDL_RenderGeometry(renderer, NULL, vertices, 3, NULL, 0);
}

void TeamChangeButton::draw_pressed(SDL_Renderer* renderer){
	draw_arrow(renderer, text_color);
}

void TeamChangeButton::draw_released(SDL_Renderer* renderer){
	draw_arrow(renderer, line_color);
}

void TeamChangeButton::draw_inactive(SDL_Renderer* renderer){
	draw_arrow(renderer, clear_color);
}

void TeamChangeButton::on_pressed(){
	CLICK_SOUND->play();
	view.set_team(view.get_team() + increment);
}

ReadyButton::ReadyButton(
	const SDL_Rect& rect,
	PlayerView& player,
	function<bool()> allow_ready,
	GameSettingsView* view,
	GameSettingsManipulator* manipulator
) : Button(rect, true), font(*MENU_FONT, rect.h * TEXT_H), player(player), view(view), manipulator(manipulator), allow_ready(allow_ready) {}

bool ReadyButton::is_ready() const {
	return view->get_ready().count(player.get_player());
}

void ReadyButton::draw(SDL_Renderer* renderer, bool is_pressed){
    SDL_Color color = is_pressed ? active_text_color : text_color;
	if(ready.get() == nullptr || pressed != is_pressed) ready = make_unique<Msg>(
		"Ready",
		color,
		font,
		renderer
	);

	if(not_ready.get() == nullptr || pressed != is_pressed) not_ready = make_unique<Msg>(
		"Not Ready",
		color,
		font,
		renderer
	);
	
	pressed = is_pressed;
	
    color.a = 0;
	fill_back(renderer, color);
	(is_ready() ? ready : not_ready)->render_centered(get_rect().w, get_rect().h / 2, Alignment::RIGHT);
}

void ReadyButton::draw_pressed(SDL_Renderer* renderer){
	draw(renderer, true);
}

void ReadyButton::draw_released(SDL_Renderer* renderer){
	draw(renderer, false);
}

void ReadyButton::draw_inactive(SDL_Renderer* renderer){
	draw(renderer, false);
}

void ReadyButton::on_pressed(){
	if(allow_ready()) manipulator->set_ready(!view->am_i_ready());
}

int ReadyButton::get_width() const {
	auto& msg = is_ready() ? ready : not_ready;
	
	return msg.get() == nullptr ? 0 : msg->get_width();
}

#define LINE_MARGIN 0.01

#define PLAYER_TEXT_H 0.5

#define PLAYER_IMAGE_H 0.7
#define PLAYER_IMAGE_MARGIN 0.01
#define PLAYER_IMAGE_ASPECT (100. / 55)

#define PLAYER_NAME_X 0.04
#define TEAM_NAME_X 0.02
#define PLAYER_STATUS_X 0.95
#define PLAYER_READY_W 0.085

#define TEAM_CHANGE_H 0.4
#define TEAM_CHANGE_W 0.02
#define TEAM_CHANGE_X 0.96
#define TEAM_CHANGE_DY 0.05

PlayerView::PlayerView(
	const SDL_Rect& rect,
	int player,
	GameSettingsView* view, GameSettingsManipulator* manipulator,
	function<bool()> allow_ready,
	bool multi_peer
) : SubView(rect, true),
    font(*MENU_FONT, rect.h * TEXT_H * PLAYER_TEXT_H),
	player(player),
	view(view), manipulator(manipulator),
	using_ready_button(false),
	allow_ready(allow_ready),
	multi_peer(multi_peer) {
		
	SDL_Rect button_rect;
	button_rect.x = rect.w * TEAM_CHANGE_X;
	button_rect.w = rect.w * TEAM_CHANGE_W;
	button_rect.h = rect.h * TEAM_CHANGE_H;
	
	button_rect.y = rect.h * (0.5 + TEAM_CHANGE_DY);
	inc = make_unique<TeamChangeButton>(button_rect, 1, *this);
	view_manager.add_view(inc.get());

	button_rect.y = rect.h * (0.5 - TEAM_CHANGE_DY) - button_rect.h;
	dec = make_unique<TeamChangeButton>(button_rect, -1, *this);
	view_manager.add_view(dec.get());
	
	button_rect.h = rect.h * PLAYER_TEXT_H;
	button_rect.w = rect.w * PLAYER_READY_W;
	button_rect.y = (rect.h - button_rect.h) / 2;
	button_rect.x = (rect.w * PLAYER_STATUS_X) - button_rect.w;
	ready_button = make_unique<ReadyButton>(
		button_rect,
		*this, allow_ready,
		view,
		manipulator
	);
}
	
void PlayerView::sync_display(){
	bool mine = false;
	for(auto my_player: view->get_my_players()){
		if(player == my_player) mine = true;
	}
	bool change_teams = mine && view->get_settings().using_teams;
	
	int team = view->get_settings().teams[player];
	
	inc->set_active(change_teams && team < view->get_settings().team_names.size() -1);
	dec->set_active(change_teams && team > 0);
	
	if(!multi_peer || count(view->get_host_players(), player)){
		if(using_ready_button){
			view_manager.remove_view(ready_button.get());
			using_ready_button = false;
		}
	}
	else if(!using_ready_button){
		view_manager.add_view(ready_button.get());
		using_ready_button = true;
	}
	
	if(view->am_i_ready() && !allow_ready()) manipulator->set_ready(false);
	ready_button->set_active(mine && using_ready_button && allow_ready());
}

void PlayerView::draw_content(SDL_Renderer* renderer){
	sync_display();
	if(
		name_label == nullptr ||
		name != view->get_settings().names[player]
	){
		name = view->get_settings().names[player];
		
		char name_buffer[50];
		snprintf(name_buffer, 50, "player-%d", player);
		
		name_label = make_unique<Msg>(
			name.size() ? name : name_buffer,
			text_color, font,
			renderer
		);
	}
    
    if(
        icon == nullptr ||
        color != view->get_settings().colors[player]
    ){
        color = view->get_settings().colors[player];

        icon = make_unique<Texture>(std::move(TANK_TEXTURES[color]->get_tank_image(renderer).icon));
    }
	
	if(host_label.get() == nullptr) host_label = make_unique<Msg>(
		"Host",
		text_color, font,
		renderer
	);

	fill_back(renderer, clear_color);
    
    SDL_Rect image_rect;
    image_rect.h = get_rect().h * PLAYER_IMAGE_H;
    image_rect.w = image_rect.h * PLAYER_IMAGE_ASPECT;
    image_rect.y = (get_rect().h - image_rect.h) / 2;
    image_rect.x = get_rect().w * (view->get_settings().using_teams ? PLAYER_NAME_X : TEAM_NAME_X);
    
    SDL_RenderCopy(renderer, icon->get(), NULL, &image_rect);
	
	int text_x = image_rect.w + image_rect.x + get_rect().w * PLAYER_IMAGE_MARGIN;
	name_label->render_centered(text_x, get_rect().h / 2, Alignment::LEFT);
	
	int line_start_x = text_x + name_label->get_width() + (get_rect().w * LINE_MARGIN);
	
	text_x = get_rect().w * PLAYER_STATUS_X;
	
	int line_end_x = text_x - (get_rect().w * LINE_MARGIN);
	if(multi_peer){
		if(count(view->get_host_players(), player)){
			host_label->render_centered(text_x, get_rect().h / 2, Alignment::RIGHT);
			line_end_x -= host_label->get_width();
		} else {
			line_end_x -= ready_button->get_width();
		}
	}
	
	SDL_SetRenderDrawColor(renderer, active_color.r, active_color.g, active_color.b, active_color.a);
	SDL_RenderDrawLine(
		renderer,
		line_start_x, get_rect().h / 2,
		line_end_x, get_rect().h / 2
	);
	
	view_manager.draw(renderer);
}

bool PlayerView::on_event(const SDL_Event& event){
	sync_display();
	return view_manager.handle_event(event);
}

void PlayerView::lose_focus(){
	sync_display();
	view_manager.lose_focus();
}

void PlayerView::step(){
	sync_display();
	view_manager.step();
}

int PlayerView::get_player(){
	return player;
}

void PlayerView::set_player(int player){
	if(name.size() == 0 && this->player != player) name_label = nullptr;
	this->player = player;
}

int PlayerView::get_team(){
	return view->get_settings().teams[player];
}

void PlayerView::set_team(int team){
	for(int i = 0; i < view->get_my_players().size(); i++){
		if(view->get_my_players()[i] == player) manipulator->set_player_team(i, team);
	}
}

TeamNameBox::TeamNameBox(
	const SDL_Rect& rect, int margin,
	TextCompleter& completer,
	TeamSeparator& view
) : TextBox(
		rect, false,
		*MENU_FONT,
		margin,
		text_color, {96, 96, 96, 160},
		completer
	),
	view(view) {}

void TeamNameBox::draw_back(SDL_Renderer* renderer, bool typing){
	fill_back(renderer, clear_color);
}

void TeamNameBox::on_set(const string& text){
	CLICK_SOUND->play();
	view.set_name(text);
	add_last_as_suggestion();
}

void TeamNameBox::on_active(){
	CLICK_SOUND->play();
}

string TeamNameBox::get_default_text(){
	char name[50];
	snprintf(name, 50, "team-%d", view.get_team());
	return name;
}

#define REMOVE_CROSS_RATIO (1.0/3.0)

TeamRemoveButton::TeamRemoveButton(const SDL_Rect& rect, TeamSeparator& view) : Button(rect, true), view(view) {}

void TeamRemoveButton::init(SDL_Renderer* renderer){
	if(cross.get() == nullptr) cross = make_cross(renderer, get_rect().w, REMOVE_CROSS_RATIO);
}

void TeamRemoveButton::draw_cross(SDL_Renderer* renderer){
	fill_back(renderer, clear_color);
	SDL_RenderCopyEx(renderer, cross->get(), NULL, NULL, 45.0, NULL, SDL_FLIP_NONE);
}

void TeamRemoveButton::draw_pressed(SDL_Renderer* renderer){
	init(renderer);
	SDL_SetTextureColorMod(cross->get(), 64, 0, 0);
	draw_cross(renderer);
}

void TeamRemoveButton::draw_released(SDL_Renderer* renderer){
	init(renderer);
	SDL_SetTextureColorMod(cross->get(), 128, 0, 0);
	draw_cross(renderer);
}

void TeamRemoveButton::draw_inactive(SDL_Renderer* renderer){
	init(renderer);
	SDL_SetTextureColorMod(cross->get(), 128, 64, 64);
	draw_cross(renderer);
}

void TeamRemoveButton::on_pressed(){
	CLICK_SOUND->play();
	view.remove();
}

#define TEAM_REMOVE_BUTTON_SIZE 0.5
#define TEAM_REMOVE_BUTTON_X 0.98

TeamSeparator::TeamSeparator(
	const SDL_Rect& rect,
	int team,
	GameSettingsView* view, GameSettingsManipulator* manipulator,
	TextCompleter& name_completer
) : SubView(rect, true),
	team(team),
	view(view), manipulator(manipulator) {

	SDL_Rect view_rect;
	view_rect.x = view_rect.y = 0;
	view_rect.h = rect.h;
	view_rect.w = rect.w * (TEAM_REMOVE_BUTTON_X - LINE_MARGIN) - rect.h / 2;
	
	name = make_unique<TeamNameBox>(view_rect, rect.w * TEAM_NAME_X, name_completer, *this);
	view_manager.add_view(name.get());
}

void TeamSeparator::sync_display(){
	if(view->am_i_host() && remove_button.get() == nullptr){
		SDL_Rect rect;
		rect.w = rect.h = get_rect().h * TEAM_REMOVE_BUTTON_SIZE;
		rect.y = (get_rect().h - rect.h) / 2;
		rect.x = get_rect().w * TEAM_REMOVE_BUTTON_X - rect.w / 2;

		remove_button = make_unique<TeamRemoveButton>(rect, *this);
		view_manager.add_view(remove_button.get());			
	}
	else if(!view->am_i_host() && remove_button.get() != nullptr){
		view_manager.remove_view(remove_button.get());
		remove_button = nullptr;
	}
	
	bool is_my_team = false;
	for(auto player: view->get_my_players()){
		if(view->get_settings().teams[player] == team) is_my_team = true;
	}
	name->set_active(is_my_team);
}

void TeamSeparator::draw_content(SDL_Renderer* renderer){
	sync_display();

	fill_back(renderer, clear_color);
	view_manager.draw(renderer);

	int end_x = get_rect().w * TEAM_REMOVE_BUTTON_X;
	if(view->am_i_host()) end_x -= get_rect().h / 2;

	SDL_SetRenderDrawColor(renderer, line_color.r, line_color.g, line_color.b, line_color.a);
	SDL_RenderDrawLine(renderer,
		get_rect().w * (TEAM_NAME_X + LINE_MARGIN) + name->get_text_width(), get_rect().h / 2,
		end_x, get_rect().h / 2
	);
}

bool TeamSeparator::on_event(const SDL_Event& event){
	sync_display();
	return view_manager.handle_event(event);
}

void TeamSeparator::lose_focus(){
	sync_display();
	view_manager.lose_focus();
}

void TeamSeparator::step(){
	sync_display();
	view_manager.step();
}

int TeamSeparator::get_team(){
	return team;
}

void TeamSeparator::set_team(int team){
	if(team != this->team) name->update();
	this->team = team;
}

void TeamSeparator::set_name(string name){
	manipulator->set_team_name(team, name);
}

void TeamSeparator::remove(){
	manipulator->remove_team(team);
}

TeamsButton::TeamsButton(
	const SDL_Rect& rect,
	GameSettingsView* view, GameSettingsManipulator* manipulator
) : Button(rect, false), font(*MENU_FONT, rect.h * TEXT_H), view(view), manipulator(manipulator) {}

void TeamsButton::draw_button(SDL_Renderer* renderer, const SDL_Color& color){
	fill_back(renderer, color);
	draw_frame(renderer, line_color);
	
	if(label.get() == nullptr || state != view->get_settings().using_teams) {
		state = view->get_settings().using_teams;
		
		label = make_unique<Msg>(
			state ? "Single player" : "Teams",
			text_color,
			font,
			renderer
		);
	}
	
	label->render_centered(get_rect().w / 2, get_rect().h / 2, Alignment::CENTER);
}

void TeamsButton::draw_pressed(SDL_Renderer* renderer){
	draw_button(renderer, active_color);
}

void TeamsButton::draw_released(SDL_Renderer* renderer){
	draw_button(renderer, bg_color);
}

void TeamsButton::draw_inactive(SDL_Renderer* renderer){
	draw_button(renderer, bg_color);
}

void TeamsButton::on_pressed(){
	CLICK_SOUND->play();
	manipulator->set_teams(!view->get_settings().using_teams);
}

TeamAddButton::TeamAddButton(
	const SDL_Rect& rect,
	GameSettingsManipulator* manipulator
) : Button(rect, false), font(*MENU_FONT, rect.h * TEXT_H), manipulator(manipulator) {}

void TeamAddButton::draw_button(SDL_Renderer* renderer, const SDL_Color& color){
	fill_back(renderer, color);
	draw_frame(renderer, line_color);
	
	if(label.get() == nullptr) label = make_unique<Msg>(
		"Add Team",
		text_color,
		font,
		renderer
	);
	
	label->render_centered(get_rect().w / 2, get_rect().h / 2, Alignment::CENTER);
}

void TeamAddButton::draw_pressed(SDL_Renderer* renderer){
	draw_button(renderer, active_color);
}

void TeamAddButton::draw_released(SDL_Renderer* renderer){
	draw_button(renderer, bg_color);
}

void TeamAddButton::draw_inactive(SDL_Renderer* renderer){
	draw_button(renderer, bg_color);
}

void TeamAddButton::on_pressed(){
	CLICK_SOUND->play();
	manipulator->add_team();
}

#define PLAYER_VIEW_H 0.07
#define TEAM_VIEW_H 0.05

#define PLAYERS_SPACE 0.03

#define TEAMS_BUTTON_MARGIN 0.02
#define TEAMS_BUTTON_H 0.07

PlayersView::PlayersView(
	const SDL_Rect& rect,
	GameSettingsView* view, GameSettingsManipulator* manipulator,
	TextCompleter& name_completer,
	function<bool()> allow_ready,
	bool multi_peer
) : SubView(rect, false),
	view(view), manipulator(manipulator),
	name_completer(name_completer),
	allow_ready(allow_ready),
	multi_peer(multi_peer) {

	SDL_Rect button_rect;
	button_rect.x = rect.w * TEAMS_BUTTON_MARGIN;
	button_rect.w = rect.w - button_rect.x * 2;
	button_rect.h = rect.h * TEAMS_BUTTON_H;
	button_rect.y = -button_rect.h;

	using_teams_button = make_unique<TeamsButton>(button_rect, view, manipulator);
	view_manager.add_view(using_teams_button.get());
	
	button_rect.x = rect.w * TEAMS_BUTTON_MARGIN;
	button_rect.w = rect.w - button_rect.x * 2;
	button_rect.h = rect.h * TEAMS_BUTTON_H;
	button_rect.y = rect.h;

	add_team_button = make_unique<TeamAddButton>(button_rect, manipulator);
	view_manager.add_view(add_team_button.get());
}

void PlayersView::sync_displays(){
	SDL_Rect rect;
	rect.x = 0;
	rect.w = get_rect().w;
	rect.y = get_rect().h;
	
	rect.h = get_rect().h * PLAYER_VIEW_H;
	for(int i = 0; i < players.size(); i++){
		players[i]->set_player(i);
	}
	while(players.size() < view->get_settings().teams.size()){
		players.push_back(make_unique<PlayerView>(
			rect,
			players.size(),
			view, manipulator,
			allow_ready,
			multi_peer
		));
		view_manager.add_view(players.back().get());
	}

	if(view->get_settings().using_teams){
		rect.h = get_rect().h * TEAM_VIEW_H;
		for(int i = 0; i < teams.size(); i++){
			teams[i]->set_team(i);
		}
		while(teams.size() < view->get_settings().team_names.size()){
			teams.push_back(make_unique<TeamSeparator>(
				rect,
				teams.size(),
				view, manipulator,
				name_completer
			));
			view_manager.add_view(teams.back().get());
		}
	}
	else{
		for(auto& team: teams) view_manager.remove_view(team.get());
		teams.clear();
	}
	
	using_teams_button->set_active(view->am_i_host());
	
	add_team_button->set_active(view->am_i_host() && view->get_settings().using_teams);
}

bool PlayersView::on_event(const SDL_Event& event){
	sync_displays();
	return view_manager.handle_event(event);
}

void PlayersView::draw_content(SDL_Renderer* renderer){
	sync_displays();
	fill_back(renderer, bg_color);

	view_manager.draw(renderer);
}

void PlayersView::lose_focus(){
	sync_displays();
	view_manager.lose_focus();
}

#define PLAYER_FOLLOW_SPEED 5

void PlayersView::step(){
	sync_displays();

	removed_players.clear();
	removed_teams.clear();

	vector<SubView*> views;
	
	if(view->get_settings().using_teams){
		vector<vector<int>> team_players(teams.size());
        
        
		for(int i = 0; i < view->get_settings().teams.size(); i++){
			team_players[view->get_settings().teams[i]].push_back(i);
		}
		
		for(int i = 0; i < teams.size(); i++){
			views.push_back(teams[i].get());
			for(auto player: team_players[i]){
				views.push_back(players[player].get());
			}
		}
	}
	else{
		for(auto& view: players) views.push_back(view.get());
	}
	
	int y = get_rect().h * PLAYERS_SPACE;
	
	int using_teams_button_y = -using_teams_button->get_rect().h;

	if(view->am_i_host()){
		using_teams_button_y = y;
		y += get_rect().h * PLAYERS_SPACE + using_teams_button->get_rect().h;
	}
	
	using_teams_button->move(using_teams_button->get_rect().x, follow(
		using_teams_button->get_rect().y,
		using_teams_button_y,
		PLAYER_FOLLOW_SPEED
	));

	for(auto view: views){
		view->move(0, follow(
			view->get_rect().y,
			y,
			PLAYER_FOLLOW_SPEED
		));

		y += view->get_rect().h;
	}
	
	int add_team_button_y = get_rect().h;
	
	if(view->am_i_host() && view->get_settings().using_teams){
		y += get_rect().h * PLAYERS_SPACE;
		
		add_team_button_y = y;
	}

	add_team_button->move(add_team_button->get_rect().x, follow(
		add_team_button->get_rect().y,
		add_team_button_y,
		PLAYER_FOLLOW_SPEED
	));

	view_manager.step();
}

void PlayersView::on_player_removed(int player_num){
	removed_players.push_back(pop_index(players, player_num));
	view_manager.remove_view(removed_players.back().get());
	
	sync_displays();
}


void PlayersView::on_team_removed(int team_num) {
	if(team_num < teams.size()) {
		removed_teams.push_back(pop_index(teams, team_num));
		view_manager.remove_view(removed_teams.back().get());
	}
	sync_displays();
}

#define MENU_H 0.05

GameSettingsMenus::GameSettingsMenus(
	const SDL_Rect& rect,
	GameCreator& game_creator,
	function<bool()> allow_ready,
	TextCompleter& name_completer
) : allow_ready(allow_ready),
    view(game_creator.get_view()),
    manipulator(game_creator.get_manipulator()),
    observer_hub(game_creator.get_observer_hub()),
    name_completer(name_completer),
    multi_peer(game_creator.is_multi_peer()),
	TabView(
		rect, rect.h * MENU_H, false,
		*MENU_FONT, ::text_color, 20
	) {}
	
GameSettingsMenus::~GameSettingsMenus(){
	if(players.get() != nullptr){
		observer_hub->remove_observer(players.get());
	}
}

vector<TabView::ViewDescriptor> GameSettingsMenus::init_subviews(const SDL_Rect& rect){
	settings = make_unique<GameSettingsMenu>(rect, view, manipulator);
	players = make_unique<PlayersView>(rect, view, manipulator, name_completer, allow_ready, multi_peer);
	observer_hub->add_observer(players.get());

	return vector<TabView::ViewDescriptor>({
		{
			.view = players.get(),
			.name = "Players",
		},
		{
			.view = settings.get(),
			.name = "Settings",
		},
	});
}

void GameSettingsMenus::on_changed(){
	CLICK_SOUND->play();
}

void GameSettingsMenus::draw_button_back(SDL_Renderer* renderer, const SubView& view, TabView::State state){
	view.fill_back(renderer, state == TabView::State::PRESSED ? active_color : bg_color);

	SDL_SetRenderDrawColor(renderer, line_color.r, line_color.g, line_color.b, line_color.a);
	SDL_Rect rect = view.get_rect();

	switch(state){
	case TabView::State::CURRENT:
		rect.h += 1;
	case TabView::State::PRESSED:
	case TabView::State::RELEASED:
	case TabView::State::BACK:
		rect.x = rect.y = 0;
		
		SDL_RenderDrawRect(renderer, &rect);
		break;
	}
}


