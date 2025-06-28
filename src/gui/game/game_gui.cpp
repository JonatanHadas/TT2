#include "game_gui.h"

#include "../utils/sounds.h"

const auto& EXPLOSION_SOUND = register_sound("explosion", 1.0);
const auto& SMALL_EXPLOSION_SOUND = register_sound("explosion_small", 1.0);

const auto& COLLISION_SOUND = register_sound("collision", 0.25);

const auto& LASER_SOUND = register_sound("laser", 1.0);
const auto& DEATH_RAY_LOAD_SOUND = register_sound("rayload", 1.0);
const auto& DEATH_RAY_FIRE_SOUND = register_sound("raygun", 1.0);

const auto& MINE_ON_SOUND = register_sound("on", 1.0);
const auto& MINE_OFF_SOUND = register_sound("off", 1.0);

const auto& UPGRADE_SPAWN_SOUND = register_sound("pop_up", 0.01);
const auto& UPGRADE_TAKE_SOUND = register_sound("take", 1.0);

const auto& BEEP_SOUND = register_sound("beep", 1.0);
const auto& BROADCAST_SOUND = register_sound("broadcast", 0.125);

GameSoundManager::~GameSoundManager(){
    Sound::silence_all();
}

void GameSoundManager::player_died(int player){
    EXPLOSION_SOUND->play();
}

void GameSoundManager::upgrade_spawned(){
    UPGRADE_SPAWN_SOUND->play();
}
void GameSoundManager::upgrade_taken(){
    UPGRADE_TAKE_SOUND->play();
}

void GameSoundManager::shot_fired(ShotDetails::Type type){
    switch(type){
    case ShotDetails::Type::LASER:
        LASER_SOUND->play();
        break;
    }
}
void GameSoundManager::shot_deflected(ShotDetails::Type type){
    switch(type){
    case ShotDetails::Type::ROUND:
        COLLISION_SOUND->play();
        break;
    }    
}

void GameSoundManager::missile_timer(const MissileDetails& missile, int target){
    if(target == -1){
        BROADCAST_SOUND->play();
    }
    else{
        BEEP_SOUND->play();
    }
}

void GameSoundManager::missile_deflected(){
    COLLISION_SOUND->play();
}

void GameSoundManager::death_ray_loading(){
    DEATH_RAY_LOAD_SOUND->play();
}
void GameSoundManager::death_ray_fired(){
    DEATH_RAY_FIRE_SOUND->play();
}

void GameSoundManager::mine_placed(const MineDetails& mine){
    MINE_ON_SOUND->play();
}
void GameSoundManager::mine_activated(){
    MINE_OFF_SOUND->play();
}
void GameSoundManager::explosion(){
    SMALL_EXPLOSION_SOUND->play();
}

GameGui::GameGui(
	GameView* view,
	GameAdvancer* advancer,
    GameEventListenerHub* listener_hub,
	const GameSettings& settings,
	map<PlayerInterface*, unique_ptr<Controller>>&& controllers
) :
	settings(settings),
	drawer(view, listener_hub, this->settings),
	view(view),
	advancer(advancer),
    listener_hub(listener_hub),
	controllers(move(controllers)) {

    listener_hub->add_listener(&sounds);
}

GameGui::~GameGui(){
    listener_hub->remove_listener(&sounds);
}

bool GameGui::step(){
    if(view->is_over()) return true;

	for(auto& [interface, controller]: controllers){
		interface->step(view->get_round(), controller->get_state());
	}

	advancer->allow_step();
	advancer->advance();

	drawer.step();
	return false;
}

bool GameGui::handle_event(const SDL_Event& event){
	switch(event.type){
	case SDL_KEYDOWN:
		switch(event.key.keysym.scancode){
		case SDL_SCANCODE_ESCAPE:
			return true;
		}
		break;
	}
	for(auto& entry: controllers){
		entry.second->handle_event(event);
	}
	return false;
}

void GameGui::draw(SDL_Renderer* renderer){
	drawer.draw(renderer);
}

unique_ptr<ScoreBoard> GameGui::get_score_board(){
	if(!view->is_over()) return nullptr;
	return make_unique<ScoreBoard>(settings, view);
}
