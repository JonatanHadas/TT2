#ifndef _GAME_GUI_H
#define _GAME_GUI_H

#include "../gui.h"

#include "../../game/data/game_settings.h"
#include "../../game/interface/game_view.h"
#include "../../game/interface/game_advancer.h"
#include "../../game/interface/player_interface.h"
#include "../../game/interface/game_event_listener_hub.h"

#include "../controls/controller.h"

#include "game_drawer.h"
#include "score_board.h"

#include <memory>
#include <map>

using namespace std;

class GameSoundManager : public GameEventListenerHub{
public:
    ~GameSoundManager();

    void player_died(int player);
    
    void upgrade_spawned();
    void upgrade_taken();
    
    void shot_fired(ShotDetails::Type type);
    void shot_deflected(ShotDetails::Type type);

    void missile_timer(const MissileDetails& missile, int target);
    void missile_deflected();

    void death_ray_loading();
    void death_ray_fired();
    
    void mine_placed(const MineDetails& mine);
    void mine_activated();
    void explosion();
};

class GameGui : public Gui{
	const GameSettings settings;
	
	GameDrawer drawer;
    GameSoundManager sounds;

	GameView* view;
	GameAdvancer* advancer;
	map<PlayerInterface*, unique_ptr<Controller>> controllers;
    GameEventListenerHub* listener_hub;

public:
	GameGui(
		GameView* view,
		GameAdvancer* advancer,
        GameEventListenerHub* listener_hub,
		const GameSettings& settings,
		map<PlayerInterface*, unique_ptr<Controller>>&& controllers
	);

	GameGui(GameGui&&) = delete;
	GameGui(const GameGui&) = delete;
	
	~GameGui();
	
	GameGui& operator=(GameGui&&) = delete;
	GameGui& operator=(const GameGui&) = delete;

	bool step();
	bool handle_event(const SDL_Event& event);
	void draw(SDL_Renderer* renderer);
    
    unique_ptr<ScoreBoard> get_score_board();
};

#endif
