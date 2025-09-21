#include "settings_client.h"

#include "../protocol.h"
#include "../../utils/serialization.h"

#include <sstream>

SettingsClient::SettingsClient(Client& client) : client(client) {};

void SettingsClient::send(const string& packet){
    client.send((channel_id_t)ChannelId::MAIN, packet, true);
}

void SettingsClient::add_player(){
    ostringstream packet;
    serialize_value(packet, (unsigned char)MessageType::SETTINGS);
    serialize_value(packet, (unsigned char)SettingsAction::ADD_PLAYER);

    send(packet.str());
}
void SettingsClient::remove_player(int index){
    ostringstream packet;
    serialize_value(packet, (unsigned char)MessageType::SETTINGS);
    serialize_value(packet, (unsigned char)SettingsAction::REMOVE_PLAYER);
    serialize_value(packet, index);

    send(packet.str());
}

void SettingsClient::set_player_name(int index, string name){
    ostringstream packet;
    serialize_value(packet, (unsigned char)MessageType::SETTINGS);
    serialize_value(packet, (unsigned char)SettingsAction::SET_PLAYER_NAME);
    serialize_value(packet, index);
    serialize_value(packet, name);

    send(packet.str());
}
void SettingsClient::set_player_color(int index, int color){
    ostringstream packet;
    serialize_value(packet, (unsigned char)MessageType::SETTINGS);
    serialize_value(packet, (unsigned char)SettingsAction::SET_PLAYER_COLOR);
    serialize_value(packet, index);
    serialize_value(packet, color);

    send(packet.str());
}

void SettingsClient::set_teams(bool using_teams){
    ostringstream packet;
    serialize_value(packet, (unsigned char)MessageType::SETTINGS);
    serialize_value(packet, (unsigned char)SettingsAction::SET_TEAMS);
    serialize_value(packet, using_teams);

    send(packet.str());
}
void SettingsClient::add_team(){
    ostringstream packet;
    serialize_value(packet, (unsigned char)MessageType::SETTINGS);
    serialize_value(packet, (unsigned char)SettingsAction::ADD_TEAM);

    send(packet.str());
}
void SettingsClient::remove_team(int team){
    ostringstream packet;
    serialize_value(packet, (unsigned char)MessageType::SETTINGS);
    serialize_value(packet, (unsigned char)SettingsAction::REMOVE_TEAM);
    serialize_value(packet, team);

    send(packet.str());
}
void SettingsClient::set_player_team(int index, int team){
    ostringstream packet;
    serialize_value(packet, (unsigned char)MessageType::SETTINGS);
    serialize_value(packet, (unsigned char)SettingsAction::SET_PLAYER_TEAM);
    serialize_value(packet, index);
    serialize_value(packet, team);

    send(packet.str());
}

void SettingsClient::set_team_name(int team, string name){
    ostringstream packet;
    serialize_value(packet, (unsigned char)MessageType::SETTINGS);
    serialize_value(packet, (unsigned char)SettingsAction::SET_TEAM_NAME);
    serialize_value(packet, team);
    serialize_value(packet, name);

    send(packet.str());
}

void SettingsClient::set_allowed_upgrade(Upgrade::Type upgrade, bool allowed){
    ostringstream packet;
    serialize_value(packet, (unsigned char)MessageType::SETTINGS);
    serialize_value(packet, (unsigned char)SettingsAction::SET_ALLOWED_UPGRADE);
    serialize_value(packet, upgrade);
    serialize_value(packet, allowed);

    send(packet.str());
}

void SettingsClient::set_win_criterion(WinCriterion criterion){
    ostringstream packet;
    serialize_value(packet, (unsigned char)MessageType::SETTINGS);
    serialize_value(packet, (unsigned char)SettingsAction::SET_WIN_CRITERION);
    serialize_value(packet, criterion);

    send(packet.str());
}
void SettingsClient::set_scoring_method(ScoringMethod method){
    ostringstream packet;
    serialize_value(packet, (unsigned char)MessageType::SETTINGS);
    serialize_value(packet, (unsigned char)SettingsAction::SET_SCORING_METHOD);
    serialize_value(packet, method);

    send(packet.str());
}
void SettingsClient::set_win_amount(int amount){
    ostringstream packet;
    serialize_value(packet, (unsigned char)MessageType::SETTINGS);
    serialize_value(packet, (unsigned char)SettingsAction::SET_WIN_AMOUNT);
    serialize_value(packet, amount);

    send(packet.str());
}
void SettingsClient::set_tie_break(int threshold){
    ostringstream packet;
    serialize_value(packet, (unsigned char)MessageType::SETTINGS);
    serialize_value(packet, (unsigned char)SettingsAction::SET_TIE_BREAK);
    serialize_value(packet, threshold);

    send(packet.str());
}

void SettingsClient::set_ready(bool is_ready){
    ostringstream packet;
    serialize_value(packet, (unsigned char)MessageType::SETTINGS);
    serialize_value(packet, (unsigned char)SettingsAction::SET_READY);
    serialize_value(packet, is_ready);

    send(packet.str());
}
void SettingsClient::start_countdown(){
    ostringstream packet;
    serialize_value(packet, (unsigned char)MessageType::SETTINGS);
    serialize_value(packet, (unsigned char)SettingsAction::START_COUNTDOWN);

    send(packet.str());
}
void SettingsClient::start_game(){
    ostringstream packet;
    serialize_value(packet, (unsigned char)MessageType::SETTINGS);
    serialize_value(packet, (unsigned char)SettingsAction::START_GAME);

    send(packet.str());
}

class InitHandler : public PacketHandler{
    GameSettingsObserver& observer;
public:
    InitHandler(GameSettingsObserver& observer) : observer(observer) {}
    void handle_message(istream& input){
        auto settings = deserialize_value<GameSettings>(input);
        observer.init(settings);
    }
};

class OnPlayerAddedHandler : public PacketHandler{
    GameSettingsObserver& observer;
public:
    OnPlayerAddedHandler(GameSettingsObserver& observer) : observer(observer) {}
    void handle_message(istream& input){
        auto team = deserialize_value<int>(input);
        auto color = deserialize_value<int>(input);
        observer.on_player_added(team, color);
    }
};
class OnPlayerRemovedHandler : public PacketHandler{
    GameSettingsObserver& observer;
public:
    OnPlayerRemovedHandler(GameSettingsObserver& observer) : observer(observer) {}
    void handle_message(istream& input){
        auto player = deserialize_value<int>(input);
        observer.on_player_removed(player);
    }
};
class OnPlayerIndexedHandler : public PacketHandler{
    GameSettingsObserver& observer;
public:
    OnPlayerIndexedHandler(GameSettingsObserver& observer) : observer(observer) {}
    void handle_message(istream& input){
        auto index = deserialize_value<int>(input);
        auto player = deserialize_value<int>(input);
        observer.on_player_indexed(index, player);
    }
};

class OnPlayerNameChangedHandler : public PacketHandler{
    GameSettingsObserver& observer;
public:
    OnPlayerNameChangedHandler(GameSettingsObserver& observer) : observer(observer) {}
    void handle_message(istream& input){
        auto player = deserialize_value<int>(input);
        auto name = deserialize_value<string>(input);
        observer.on_player_name_changed(player, name);
    }
};
class OnPlayerColorChangedHandler : public PacketHandler{
    GameSettingsObserver& observer;
public:
    OnPlayerColorChangedHandler(GameSettingsObserver& observer) : observer(observer) {}
    void handle_message(istream& input){
        auto player = deserialize_value<int>(input);
        auto color = deserialize_value<int>(input);
        observer.on_player_color_changed(player, color);
    }
};

class OnTeamsChangedHandler : public PacketHandler{
    GameSettingsObserver& observer;
public:
    OnTeamsChangedHandler(GameSettingsObserver& observer) : observer(observer) {}
    void handle_message(istream& input){
        auto using_teams = deserialize_value<bool>(input);
        observer.on_teams_changed(using_teams);
    }
};
class OnTeamAddedHandler : public PacketHandler{
    GameSettingsObserver& observer;
public:
    OnTeamAddedHandler(GameSettingsObserver& observer) : observer(observer) {}
    void handle_message(istream& input){
        observer.on_team_added();
    }
};
class OnTeamRemovedHandler : public PacketHandler{
    GameSettingsObserver& observer;
public:
    OnTeamRemovedHandler(GameSettingsObserver& observer) : observer(observer) {}
    void handle_message(istream& input){
        auto team_num = deserialize_value<int>(input);
        observer.on_team_removed(team_num);
    }
};
class OnPlayerTeamChangedHandler : public PacketHandler{
    GameSettingsObserver& observer;
public:
    OnPlayerTeamChangedHandler(GameSettingsObserver& observer) : observer(observer) {}
    void handle_message(istream& input){
        auto player = deserialize_value<int>(input);
        auto team = deserialize_value<int>(input);
        observer.on_player_team_changed(player, team);
    }
};

class OnTeamNameChangedHandler : public PacketHandler{
    GameSettingsObserver& observer;
public:
    OnTeamNameChangedHandler(GameSettingsObserver& observer) : observer(observer) {}
    void handle_message(istream& input){
        auto team = deserialize_value<int>(input);
        auto name = deserialize_value<string>(input);
        observer.on_team_name_changed(team, name);
    }
};

class OnUpgradeChangedHandler : public PacketHandler{
    GameSettingsObserver& observer;
public:
    OnUpgradeChangedHandler(GameSettingsObserver& observer) : observer(observer) {}
    void handle_message(istream& input){
        auto upgrade = deserialize_value<Upgrade::Type>(input);
        auto allowed = deserialize_value<bool>(input);
        observer.on_upgrade_changed(upgrade, allowed);
    }
};

class OnScoringMethodChangedHandler : public PacketHandler{
    GameSettingsObserver& observer;
public:
    OnScoringMethodChangedHandler(GameSettingsObserver& observer) : observer(observer) {}
    void handle_message(istream& input){
        auto method = deserialize_value<ScoringMethod>(input);
        observer.on_scoring_method_changed(method);
    }
};
class OnWinCriterionChangedHandler : public PacketHandler{
    GameSettingsObserver& observer;
public:
    OnWinCriterionChangedHandler(GameSettingsObserver& observer) : observer(observer) {}
    void handle_message(istream& input){
        auto criterion = deserialize_value<WinCriterion>(input);
        observer.on_win_criterion_changed(criterion);
    }
};
class OnWinAmountChangedHandler : public PacketHandler{
    GameSettingsObserver& observer;
public:
    OnWinAmountChangedHandler(GameSettingsObserver& observer) : observer(observer) {}
    void handle_message(istream& input){
        auto amount = deserialize_value<int>(input);
        observer.on_win_amount_changed(amount);
    }
};
class OnTieBreakChangedHandler : public PacketHandler{
    GameSettingsObserver& observer;
public:
    OnTieBreakChangedHandler(GameSettingsObserver& observer) : observer(observer) {}
    void handle_message(istream& input){
        auto threshold = deserialize_value<int>(input);
        observer.on_tie_break_changed(threshold);
    }
};

class SetHostPlayerHandler : public PacketHandler{
    GameSettingsObserver& observer;
public:
    SetHostPlayerHandler(GameSettingsObserver& observer) : observer(observer) {}
    void handle_message(istream& input){
        auto player = deserialize_value<int>(input);
        observer.set_host_player(player);
    }
};
class SetHostHandler : public PacketHandler{
    GameSettingsObserver& observer;
public:
    SetHostHandler(GameSettingsObserver& observer) : observer(observer) {}
    void handle_message(istream& input){
        observer.set_host();
    }
};

class OnPlayerReadyHandler : public PacketHandler{
    GameSettingsObserver& observer;
public:
    OnPlayerReadyHandler(GameSettingsObserver& observer) : observer(observer) {}
    void handle_message(istream& input){
        auto player = deserialize_value<int>(input);
        auto is_ready = deserialize_value<bool>(input);
        observer.on_player_ready(player, is_ready);
    }
};
class OnResetAllReadyHandler : public PacketHandler{
    GameSettingsObserver& observer;
public:
    OnResetAllReadyHandler(GameSettingsObserver& observer) : observer(observer) {}
    void handle_message(istream& input){
        observer.on_reset_all_ready();
    }
};
class OnCountdownStartedHandler : public PacketHandler{
    GameSettingsObserver& observer;
public:
    OnCountdownStartedHandler(GameSettingsObserver& observer) : observer(observer) {}
    void handle_message(istream& input){
        observer.on_countdown_started();
    }
};
class OnGameStartedHandler : public PacketHandler{
    GameSettingsObserver& observer;
public:
    OnGameStartedHandler(GameSettingsObserver& observer) : observer(observer) {}
    void handle_message(istream& input){
        observer.on_game_started();
    }
};

unique_ptr<PacketHandler> SettingsClient::create_handler(GameSettingsObserver& observer){
    map<unsigned char, unique_ptr<PacketHandler>> handlers;
	handlers.insert({(unsigned char)SettingsEvent::INIT, make_unique<InitHandler>(observer)});
	handlers.insert({(unsigned char)SettingsEvent::ON_PLAYER_ADDED, make_unique<OnPlayerAddedHandler>(observer)});
	handlers.insert({(unsigned char)SettingsEvent::ON_PLAYER_REMOVED, make_unique<OnPlayerRemovedHandler>(observer)});
	handlers.insert({(unsigned char)SettingsEvent::ON_PLAYER_INDEXED, make_unique<OnPlayerIndexedHandler>(observer)});
	handlers.insert({(unsigned char)SettingsEvent::ON_PLAYER_NAME_CHANGED, make_unique<OnPlayerNameChangedHandler>(observer)});
	handlers.insert({(unsigned char)SettingsEvent::ON_PLAYER_COLOR_CHANGED, make_unique<OnPlayerColorChangedHandler>(observer)});
	handlers.insert({(unsigned char)SettingsEvent::ON_TEAMS_CHANGED, make_unique<OnTeamsChangedHandler>(observer)});
	handlers.insert({(unsigned char)SettingsEvent::ON_TEAM_ADDED, make_unique<OnTeamAddedHandler>(observer)});
	handlers.insert({(unsigned char)SettingsEvent::ON_TEAM_REMOVED, make_unique<OnTeamRemovedHandler>(observer)});
	handlers.insert({(unsigned char)SettingsEvent::ON_PLAYER_TEAM_CHANGED, make_unique<OnPlayerTeamChangedHandler>(observer)});
	handlers.insert({(unsigned char)SettingsEvent::ON_TEAM_NAME_CHANGED, make_unique<OnTeamNameChangedHandler>(observer)});
	handlers.insert({(unsigned char)SettingsEvent::ON_UPGRADE_CHANGED, make_unique<OnUpgradeChangedHandler>(observer)});
    handlers.insert({(unsigned char)SettingsEvent::ON_SCORING_METHOD_CHANGED, make_unique<OnScoringMethodChangedHandler>(observer)});
	handlers.insert({(unsigned char)SettingsEvent::ON_WIN_CRITERION_CHANGED, make_unique<OnWinCriterionChangedHandler>(observer)});
	handlers.insert({(unsigned char)SettingsEvent::ON_WIN_AMOUNT_CHANGED, make_unique<OnWinAmountChangedHandler>(observer)});
	handlers.insert({(unsigned char)SettingsEvent::ON_TIE_BREAK_CHANGED, make_unique<OnTieBreakChangedHandler>(observer)});
	handlers.insert({(unsigned char)SettingsEvent::SET_HOST_PLAYER, make_unique<SetHostPlayerHandler>(observer)});
	handlers.insert({(unsigned char)SettingsEvent::SET_HOST, make_unique<SetHostHandler>(observer)});
	handlers.insert({(unsigned char)SettingsEvent::ON_PLAYER_READY, make_unique<OnPlayerReadyHandler>(observer)});
	handlers.insert({(unsigned char)SettingsEvent::ON_RESET_ALL_READY, make_unique<OnResetAllReadyHandler>(observer)});
	handlers.insert({(unsigned char)SettingsEvent::ON_COUNTDOWN_STARTED, make_unique<OnCountdownStartedHandler>(observer)});
	handlers.insert({(unsigned char)SettingsEvent::ON_GAME_STARTED, make_unique<OnGameStartedHandler>(observer)});
    return make_unique<PacketRouter>(move(handlers));
}
