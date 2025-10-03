#ifndef _PROTOCOL_H
#define _PROTOCOL_H

#define PORT 9836

enum class ChannelId : channel_id_t{
    MAIN = 0,
    UNRELIABLE = 1,
    COUNT = 2
};

enum class MessageType : unsigned char{
    SETTINGS = 0,
    GAME = 1
};

enum class SettingsEvent : unsigned char{
    INIT = 0x0,

    ON_PLAYER_ADDED = 0x10,
    ON_PLAYER_REMOVED = 0x11,
    ON_PLAYER_INDEXED = 0x12,

    ON_PLAYER_NAME_CHANGED = 0x20,
    ON_PLAYER_COLOR_CHANGED = 0x21,

    ON_TEAMS_CHANGED = 0x30,
    ON_TEAM_ADDED = 0x31,
    ON_TEAM_REMOVED = 0x32,
    ON_PLAYER_TEAM_CHANGED = 0x33,

    ON_TEAM_NAME_CHANGED = 0x40,

    ON_UPGRADE_CHANGED = 0x50,

    ON_SCORING_METHOD_CHANGED = 0x60,
    ON_WIN_CRITERION_CHANGED = 0x61,
    ON_WIN_AMOUNT_CHANGED = 0x62,
    ON_TIE_BREAK_CHANGED = 0x63,

    SET_HOST_PLAYER = 0x70,
    SET_HOST = 0x71,

    ON_PLAYER_READY = 0x80,
    ON_RESET_ALL_READY = 0x81,

    ON_COUNTDOWN_STARTED = 0x90,
    ON_GAME_STARTED = 0x91
};

enum class SettingsAction : unsigned char{
	ADD_PLAYER = 0x0,
	REMOVE_PLAYER = 0x1,
	
	SET_PLAYER_NAME = 0x10,
	SET_PLAYER_COLOR = 0x11,
	
	SET_TEAMS = 0x20,
	ADD_TEAM = 0x21,
	REMOVE_TEAM = 0x22,
	SET_PLAYER_TEAM = 0x23,
	
	SET_TEAM_NAME = 0x30,
	
	SET_ALLOWED_UPGRADE = 0x40,
	
	SET_WIN_CRITERION = 0x50,
	SET_SCORING_METHOD = 0x51,
	SET_WIN_AMOUNT = 0x52,
	SET_TIE_BREAK = 0x53,
	
	SET_READY = 0x60,
	START_COUNTDOWN = 0x61,
	START_GAME = 0x62
};

enum class GameEvent : unsigned char{
    ON_NEW_ROUND = 0x0,

    UPDATE_TANK = 0x10,
    UPDATE_MISSILE = 0x11,
    
    ON_UPGRADE_ADDED = 0x20,
    ON_UPGRADE_TAKEN = 0x21,
    
    ON_SHOT_ADDED = 0x30,
    ON_MISSILE_ADDED = 0x31,
    ON_DEATH_RAY_ADDED = 0x32,
    ON_MINE_ADDED = 0x33,
    
    ON_EXPLOSION = 0x40,
    
	ON_SHOT_REMOVED = 0x50,
	ON_MISSILE_REMOVED = 0x51,
	ON_DEATH_RAY_REMOVED = 0x52,
    ON_MINE_REMOVED = 0x53,
    
    ON_SCORE_CHANGED = 0x60,
    ON_GAME_OVER = 0x61
};

enum class PlayerAction : unsigned char{
    STEP = 0x0,
    SET_ACTIVE = 0x1,
};

#endif
