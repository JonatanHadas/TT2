#ifndef _PLAYERS_SUBVIEW_H
#define _PLAYERS_SUBVIEW_H

#include "../../game/interface/game_settings_view.h"
#include "../../game/interface/game_settings_manipulator.h"

#include "../utils/subview_manager.h"
#include "../utils/subview.h"
#include "../utils/button.h"
#include "../utils/textbox.h"
#include "key_choice_button.h"

#include "player_settings.h"

#include "../controls/keyset.h"

#include <vector>
#include <memory>

using namespace std;

class PlayerMenu;
class PlayersMenu;

class PlayerRemoveButton : public Button {
	unique_ptr<Texture> cross;
	
	PlayerMenu& player;

	void init(SDL_Renderer* renderer);
	void draw_button(SDL_Renderer* renderer);
protected:
	void draw_pressed(SDL_Renderer* renderer);
	void draw_released(SDL_Renderer* renderer);
	void draw_inactive(SDL_Renderer* renderer);

	void on_pressed();
public:
	PlayerRemoveButton(const SDL_Rect& rect, PlayerMenu& player);
};

class PlayerNameBox : public TextBox {
	PlayerMenu& player;
protected:
	void draw_back(SDL_Renderer* renderer, bool typing);
	void on_set(const string& text);
	string get_default_text();
	void on_active();
public:
	PlayerNameBox(
		const SDL_Rect& rect, int margin,
		TextCompleter& completer,
		PlayerMenu& player
	);
};

class PlayerKeyButton : public KeyChoiceButton {
	function<SDL_Scancode&(KeySet&)> key_choice;
	
	PlayerMenu& player;
protected:	
	bool on_set(SDL_Scancode key);
	void on_active();

	void draw_back(SDL_Renderer* renderer, bool active, bool empty);
public:
	PlayerKeyButton(
		const SDL_Rect& rect, PlayerMenu& player,
		function<SDL_Scancode&(KeySet&)> key_choice
	);
};

class PlayerColorButton : public Button {
	PlayerMenu& player;
	void draw_back(SDL_Renderer* renderer);
protected:
	void draw_pressed(SDL_Renderer* renderer);
	void draw_released(SDL_Renderer* renderer);
	void draw_inactive(SDL_Renderer* renderer);

	void on_pressed();
public:
	PlayerColorButton(const SDL_Rect& rect, PlayerMenu& player);
};

class ColorButton : public Button {
	PlayerMenu& player;
	int color;
	unique_ptr<Texture> cross;

	void init(SDL_Renderer* renderer);
	void draw_back(SDL_Renderer* renderer);
protected:
	void draw_pressed(SDL_Renderer* renderer);
	void draw_released(SDL_Renderer* renderer);
	void draw_inactive(SDL_Renderer* renderer);

	void on_pressed();
public:
	ColorButton(const SDL_Rect& rect, int color, PlayerMenu& player);
};

class ColorMenu : public SubView {
	PlayerMenu& player;
	
	SubViewManager manager;
	vector<unique_ptr<ColorButton>> buttons;
protected:
	bool on_event(const SDL_Event& event);
	void draw_content(SDL_Renderer* renderer);
public:
	ColorMenu(const SDL_Rect& first_rect, int width, PlayerMenu& player);

	void lose_focus();
	void step();
};

class PlayerMenu : public SubView {
	int id;
	PlayerSettings& settings;
	KeySetManager& key_manager;
	
	int keys_id;
	
	unique_ptr<PlayerRemoveButton> remove_button;
	unique_ptr<PlayerNameBox> name_box;

	unique_ptr<PlayerKeyButton> left_key, right_key, forward_key, backward_key, shoot_key;
	
	unique_ptr<PlayerColorButton> color_button;
	unique_ptr<ColorMenu> color_menu;
	bool showing_color_menu;
	
	SubViewManager view_manager;
protected:
	bool on_event(const SDL_Event& event);
	void draw_content(SDL_Renderer* renderer);
public:
	PlayerMenu(
		const SDL_Rect& rect,
		int id, PlayerSettings& settings,
		TextCompleter& name_completer,
		KeySetManager& key_manager
	);
	
	PlayerMenu(PlayerMenu&&) = delete;
	PlayerMenu(const PlayerMenu&) = delete;
	
	~PlayerMenu();

	PlayerMenu& operator=(PlayerMenu&&) = delete;
	PlayerMenu& operator=(const PlayerMenu&) = delete;
	
	void lose_focus();
	void step();
	
	void remove();

	int get_id() const;
	int get_index() const;
	const string& get_name() const;
	int get_color() const;
	const KeySet& get_keys() const;

	void set_name(const string& new_name);
	void set_color(int new_color);
	void set_keys(const KeySet& keys);
	
	const PlayerSettings& get_settings() const;
	
	void set_color_menu_open(bool open);
};

class PlayerAddButton : public Button {
	unique_ptr<Texture> cross;
	
	PlayersMenu& owner;
	
	void init(SDL_Renderer* renderer);
	void draw_button(SDL_Renderer* renderer, SDL_Color color);
protected:
	void draw_pressed(SDL_Renderer* renderer);
	void draw_released(SDL_Renderer* renderer);
	void draw_inactive(SDL_Renderer* renderer);
	
	void on_pressed();
public:
	PlayerAddButton(const SDL_Rect& rect, PlayersMenu& owner);
};

class PlayersMenu : public SubView {	
	SubViewManager view_manager;
	vector<unique_ptr<PlayerMenu>> players;
	unique_ptr<PlayerAddButton> add_button;
	
	KeySetManager& key_manager;
	
	PlayerSettings settings;
	
	TextCompleter& name_completer;
protected:
	bool on_event(const SDL_Event& event);
	void draw_content(SDL_Renderer* renderer);
	
	void reorganize_views();
public:
	PlayersMenu(const SDL_Rect& rect, TextCompleter& name_completer, KeySetManager& key_manager);
	
	~PlayersMenu();
	
	void lose_focus();
	void step();
	
	void attach_settings(GameSettingsView* player, GameSettingsManipulator* manipulator);
	void detach_settings();
	
	void add_player();
	
	vector<KeySet> get_keys() const;
};

#endif
