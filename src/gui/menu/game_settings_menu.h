#ifndef _GAME_SETTINGS_SUBVIEW
#define _GAME_SETTINGS_SUBVIEW

#include "../utils/subview.h"
#include "../utils/tab_view.h"
#include "../utils/button.h"
#include "../utils/textbox.h"
#include "../utils/options_menu.h"
#include "../utils/number_button.h"

#include "../utils/texts.h"

#include "../../game/interface/game_creator.h"

class GameSettingsView;

class ScoringMethodMenu : public HorizontalOptionsMenu {
	GameSettingsView* view;
	GameSettingsManipulator* manipulator;
protected:
	void on_set(int option);
public:
	ScoringMethodMenu(
		const SDL_Rect& rect, int x_margin,
		GameSettingsView* view, GameSettingsManipulator* manipulator
	);
	
	int get_option();
};

class WinCriterionMenu : public HorizontalOptionsMenu {
	GameSettingsView* view;
	GameSettingsManipulator* manipulator;
protected:
	void on_set(int option);
public:
	WinCriterionMenu(
		const SDL_Rect& rect, int x_margin,
		GameSettingsView* view, GameSettingsManipulator* manipulator
	);
	
	int get_option();
};

class WinAmountButton : public NumberButton {
	GameSettingsView* view;
	GameSettingsManipulator* manipulator;
protected:
	void on_set(int num);
public:
	WinAmountButton(
		const SDL_Rect& rect,
		GameSettingsView* view, GameSettingsManipulator* manipulator
	);
	
	int get_value();
};

class TieBreakButton : public NumberButton {
	GameSettingsView* view;
	GameSettingsManipulator* manipulator;
protected:
	void on_set(int num);
public:
	TieBreakButton(
		const SDL_Rect& rect,
		GameSettingsView* view, GameSettingsManipulator* manipulator
	);
	
	int get_value();
};

class UpgradeButton : public Button {
	Upgrade::Type upgrade;
	
	GameSettingsView* view;
	GameSettingsManipulator* manipulator;	
	
	void draw_upgrade(SDL_Renderer* renderer, bool pressed);
protected:
	void draw_pressed(SDL_Renderer* renderer);
	void draw_released(SDL_Renderer* renderer);
	void draw_inactive(SDL_Renderer* renderer);
	
	void on_pressed();
public:
	UpgradeButton(
		const SDL_Rect& rect,
		Upgrade::Type upgrade,
		GameSettingsView* view, GameSettingsManipulator* manipulator
	);
};

class GameSettingsMenu : public SubView {
	GameSettingsView* view;
	GameSettingsManipulator* manipulator;
	
	SubViewManager view_manager;
	
    const Font font;
    
	unique_ptr<Msg> scoring_label;
	unique_ptr<ScoringMethodMenu> scoring_method;
	unique_ptr<Msg> victory_label;
	unique_ptr<WinCriterionMenu> win_criterion;

	bool using_score_numbers;
	unique_ptr<Msg> score_label, round_label;
	unique_ptr<WinAmountButton> win_amount_button;
	
	unique_ptr<Msg> tie_break_label;
	unique_ptr<TieBreakButton> tie_break_button;
	
	unique_ptr<Msg> upgrade_label;
	vector<unique_ptr<UpgradeButton>> upgrades;
	
	void sync_display();
protected:
	bool on_event(const SDL_Event& event);
	void draw_content(SDL_Renderer* renderer);
public:
	GameSettingsMenu(
		const SDL_Rect& rect,
		GameSettingsView* view, GameSettingsManipulator* manipulator
	);

	void lose_focus();
	void step();
};

class PlayerView;

class TeamChangeButton : public Button {
	int increment;
	
	PlayerView& view;

	void draw_arrow(SDL_Renderer* renderer, const SDL_Color& color);
protected:
	void draw_pressed(SDL_Renderer* renderer);
	void draw_released(SDL_Renderer* renderer);
	void draw_inactive(SDL_Renderer* renderer);
	
	void on_pressed();
public:
	TeamChangeButton(
		const SDL_Rect& rect,
		int increment,
		PlayerView& view
	);
};

class ReadyButton : public Button {
	GameSettingsView* view;
	GameSettingsManipulator* manipulator;
	
	PlayerView& player;
	
	bool pressed;
	
    const Font font;
	unique_ptr<Msg> ready, not_ready;
	
	function<bool()> allow_ready;
	
	bool is_ready() const;
	
	void draw(SDL_Renderer* renderer, bool pressed);
protected:
	void draw_pressed(SDL_Renderer* renderer);
	void draw_released(SDL_Renderer* renderer);
	void draw_inactive(SDL_Renderer* renderer);
	
	void on_pressed();
public:
	ReadyButton(
		const SDL_Rect& rect,
		PlayerView& player,
		function<bool()> allow_ready,
		GameSettingsView* view,
		GameSettingsManipulator* manipulator
	);
	
	int get_width() const;
};

class PlayerView : public SubView {
	GameSettingsView* view;
	GameSettingsManipulator* manipulator;
	
	bool multi_peer;
	
	int player;
    
	int color;
    unique_ptr<Texture> icon;

    const Font font;
	string name;
	unique_ptr<Msg> name_label;

	unique_ptr<Msg> host_label;
	unique_ptr<ReadyButton> ready_button;
	bool using_ready_button;
	
	unique_ptr<TeamChangeButton> inc, dec;
	
	SubViewManager view_manager;
	
	function<bool()> allow_ready;
	
	void sync_display();
protected:
	void draw_content(SDL_Renderer* renderer);
	bool on_event(const SDL_Event& event);
public:
	PlayerView(
		const SDL_Rect& rect,
		int player,
		GameSettingsView* view, GameSettingsManipulator* manipulator,
		function<bool()> allow_ready,
		bool multi_peer
	);
	
	void lose_focus();
	void step();
	
	int get_player();
	void set_player(int player);
	
	int get_team();
	void set_team(int team);
};

class TeamSeparator;

class TeamNameBox : public TextBox {
	TeamSeparator& view;
protected:
	void draw_back(SDL_Renderer* renderer, bool typing);
	void on_set(const string& text);
	string get_default_text();
	void on_active();
public:
	TeamNameBox(
		const SDL_Rect& rect, int margin,
		TextCompleter& completer,
		TeamSeparator& view
	);
};

class TeamRemoveButton : public Button {
	unique_ptr<Texture> cross;
	
	TeamSeparator& view;
	void init(SDL_Renderer* renderer);
	void draw_cross(SDL_Renderer* renderer);
protected:
	void draw_pressed(SDL_Renderer* renderer);
	void draw_released(SDL_Renderer* renderer);
	void draw_inactive(SDL_Renderer* renderer);
	
	void on_pressed();
public:
	TeamRemoveButton(const SDL_Rect& rect, TeamSeparator& view);
};

class TeamSeparator : public SubView {
	GameSettingsView* view;
	GameSettingsManipulator* manipulator;
	
	unique_ptr<TeamNameBox> name;
	unique_ptr<TeamRemoveButton> remove_button;
	
	int team;
	
	SubViewManager view_manager;
	
	void sync_display();
protected:
	void draw_content(SDL_Renderer* renderer);
	bool on_event(const SDL_Event& event);
public:
	TeamSeparator(
		const SDL_Rect& rect,
		int team,
		GameSettingsView* view, GameSettingsManipulator* manipulator,
		TextCompleter& name_completer
	);
	
	void lose_focus();
	void step();
	
	int get_team();
	void set_team(int team);
	
	void set_name(string name);
	void remove();
};

class TeamsButton : public Button {
    const Font font;
	unique_ptr<Msg> label;
	bool state;
	
	GameSettingsView* view;
	GameSettingsManipulator* manipulator;
	
	void draw_button(SDL_Renderer* renderer, const SDL_Color& color);
protected:
	void draw_pressed(SDL_Renderer* renderer);
	void draw_released(SDL_Renderer* renderer);
	void draw_inactive(SDL_Renderer* renderer);
	
	void on_pressed();
public:
	TeamsButton(
		const SDL_Rect& rect,
		GameSettingsView* view, GameSettingsManipulator* manipulator
	);
};

class TeamAddButton : public Button {
    const Font font;
	unique_ptr<Msg> label;
	
	GameSettingsManipulator* manipulator;
	
	void draw_button(SDL_Renderer* renderer, const SDL_Color& color);
protected:
	void draw_pressed(SDL_Renderer* renderer);
	void draw_released(SDL_Renderer* renderer);
	void draw_inactive(SDL_Renderer* renderer);
	
	void on_pressed();
public:
	TeamAddButton(
		const SDL_Rect& rect,
		GameSettingsManipulator* manipulator
	); 
};

class PlayersView : public SubView, public GameSettingsObserver {
	GameSettingsView* view;
	GameSettingsManipulator* manipulator;
	
	bool multi_peer;
	bool using_teams;
	
	vector<unique_ptr<PlayerView>> players;
	vector<unique_ptr<TeamSeparator>> teams;
	
	vector<unique_ptr<PlayerView>> removed_players;
	vector<unique_ptr<TeamSeparator>> removed_teams;
	
	unique_ptr<TeamsButton> using_teams_button;
	unique_ptr<TeamAddButton> add_team_button;
	
	SubViewManager view_manager;
	
	TextCompleter& name_completer;
	
	function<bool()> allow_ready;
	
	void sync_displays();
protected:
	bool on_event(const SDL_Event& event);
	void draw_content(SDL_Renderer* renderer);
public:
	PlayersView(
		const SDL_Rect& rect,
		GameSettingsView* view, GameSettingsManipulator* manipulator,
		TextCompleter& name_completer,
		function<bool()> allow_ready,
		bool multi_peer
	);

	void lose_focus();
	void step();
	
	// Observer
	void on_player_removed(int player);
    void on_team_removed(int team);
};

class GameSettingsMenus : public TabView {
	GameSettingsView* view;
	GameSettingsManipulator* manipulator;
	GameSettingsObserverHub* observer_hub;
	bool multi_peer;

	unique_ptr<GameSettingsMenu> settings;
	unique_ptr<PlayersView> players;
	
	TextCompleter& name_completer;
	
	function<bool()> allow_ready;
protected:
	vector<TabView::ViewDescriptor> init_subviews(const SDL_Rect& rect);
	void draw_button_back(SDL_Renderer* renderer, const SubView& view, TabView::State state);
	
	void on_changed();

public:
	GameSettingsMenus(
		const SDL_Rect& rect,
		GameCreator& game_creator,
		function<bool()> allow_ready,
		TextCompleter& name_completer
	);
	
	GameSettingsMenus(const GameSettingsMenus&) = delete;
	GameSettingsMenus(GameSettingsMenus&&) = delete;

	~GameSettingsMenus();

	GameSettingsMenus& operator=(const GameSettingsMenus&) = delete;
	GameSettingsMenus& operator=(GameSettingsMenus&&) = delete;
};

#endif
