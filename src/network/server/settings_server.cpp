#include "settings_server.h"
#include "../protocol.h"
#include "../../utils/serialization.h"

#include <sstream>

class AddPlayer : public PacketHandler {
    GameSettingsManipulator* const manipulator;
public:
    AddPlayer(GameSettingsManipulator* manipulator): manipulator(manipulator) {}
    void handle_message(istream& input){
        manipulator->add_player();
    }
};
class RemovePlayer : public PacketHandler {
    GameSettingsManipulator* const manipulator;
public:
    RemovePlayer(GameSettingsManipulator* manipulator): manipulator(manipulator) {}
    void handle_message(istream& input){
        auto index = deserialize_value<int>(input);
        manipulator->remove_player(index);
    }
};

class SetPlayerName : public PacketHandler {
    GameSettingsManipulator* const manipulator;
public:
    SetPlayerName(GameSettingsManipulator* manipulator): manipulator(manipulator) {}
    void handle_message(istream& input){
        auto index = deserialize_value<int>(input);
        auto name = deserialize_value<string>(input);
        manipulator->set_player_name(index, name);
    }
};
class SetPlayerColor : public PacketHandler {
    GameSettingsManipulator* const manipulator;
public:
    SetPlayerColor(GameSettingsManipulator* manipulator): manipulator(manipulator) {}
    void handle_message(istream& input){
        auto index = deserialize_value<int>(input);
        auto color = deserialize_value<int>(input);
        manipulator->set_player_color(index, color);
    }
};

class SetTeams : public PacketHandler {
    GameSettingsManipulator* const manipulator;
public:
    SetTeams(GameSettingsManipulator* manipulator): manipulator(manipulator) {}
    void handle_message(istream& input){
        auto using_teams = deserialize_value<bool>(input);
        manipulator->set_teams(using_teams);
    }
};
class AddTeam : public PacketHandler {
    GameSettingsManipulator* const manipulator;
public:
    AddTeam(GameSettingsManipulator* manipulator): manipulator(manipulator) {}
    void handle_message(istream& input){
        manipulator->add_team();
    }
};
class RemoveTeam : public PacketHandler {
    GameSettingsManipulator* const manipulator;
public:
    RemoveTeam(GameSettingsManipulator* manipulator): manipulator(manipulator) {}
    void handle_message(istream& input){
        auto team = deserialize_value<int>(input);
        manipulator->remove_team(team);
    }
};
class SetPlayerTeam : public PacketHandler {
    GameSettingsManipulator* const manipulator;
public:
    SetPlayerTeam(GameSettingsManipulator* manipulator): manipulator(manipulator) {}
    void handle_message(istream& input){
        auto index = deserialize_value<int>(input);
        auto team = deserialize_value<int>(input);
        manipulator->set_player_team(index, team);
    }
};

class SetTeamName : public PacketHandler {
    GameSettingsManipulator* const manipulator;
public:
    SetTeamName(GameSettingsManipulator* manipulator): manipulator(manipulator) {}
    void handle_message(istream& input){
        auto team = deserialize_value<int>(input);
        auto name = deserialize_value<string>(input);
        manipulator->set_team_name(team, name);
    }
};

class SetAllowedUpgrade : public PacketHandler {
    GameSettingsManipulator* const manipulator;
public:
    SetAllowedUpgrade(GameSettingsManipulator* manipulator): manipulator(manipulator) {}
    void handle_message(istream& input){
        auto upgrade = deserialize_value<Upgrade::Type>(input);
        auto allowed = deserialize_value<bool>(input);
        manipulator->set_allowed_upgrade(upgrade, allowed);
    }
};

class SetWinCriterion : public PacketHandler {
    GameSettingsManipulator* const manipulator;
public:
    SetWinCriterion(GameSettingsManipulator* manipulator): manipulator(manipulator) {}
    void handle_message(istream& input){
        auto criterion = deserialize_value<WinCriterion>(input);
        manipulator->set_win_criterion(criterion);
    }
};
class SetScoringMethod : public PacketHandler {
    GameSettingsManipulator* const manipulator;
public:
    SetScoringMethod(GameSettingsManipulator* manipulator): manipulator(manipulator) {}
    void handle_message(istream& input){
        auto method = deserialize_value<ScoringMethod>(input);
        manipulator->set_scoring_method(method);
    }
};
class SetWinAmount : public PacketHandler {
    GameSettingsManipulator* const manipulator;
public:
    SetWinAmount(GameSettingsManipulator* manipulator): manipulator(manipulator) {}
    void handle_message(istream& input){
        auto amount = deserialize_value<int>(input);
        manipulator->set_win_amount(amount);
    }
};
class SetTieBreak : public PacketHandler {
    GameSettingsManipulator* const manipulator;
public:
    SetTieBreak(GameSettingsManipulator* manipulator): manipulator(manipulator) {}
    void handle_message(istream& input){
        auto threshold = deserialize_value<int>(input);
        manipulator->set_tie_break(threshold);
    }
};

class SetReady : public PacketHandler {
    GameSettingsManipulator* const manipulator;
public:
    SetReady(GameSettingsManipulator* manipulator): manipulator(manipulator) {}
    void handle_message(istream& input){
        auto is_ready = deserialize_value<bool>(input);
        manipulator->set_ready(is_ready);
    }
};
class StartCountDown : public PacketHandler {
    GameSettingsManipulator* const manipulator;
public:
    StartCountDown(GameSettingsManipulator* manipulator): manipulator(manipulator) {}
    void handle_message(istream& input){
        manipulator->start_countdown();
    }
};
class StartGame : public PacketHandler {
    GameSettingsManipulator* const manipulator;
public:
    StartGame(GameSettingsManipulator* manipulator): manipulator(manipulator) {}
    void handle_message(istream& input){
        manipulator->start_game();
    }
};

static inline map<unsigned char, unique_ptr<PacketHandler>> create_handlers(GameSettingsManager::Peer* settings){
    map<unsigned char, unique_ptr<PacketHandler>> handlers;
    handlers.insert({(unsigned char)SettingsAction::ADD_PLAYER, make_unique<AddPlayer>(settings)});
    handlers.insert({(unsigned char)SettingsAction::REMOVE_PLAYER, make_unique<RemovePlayer>(settings)});
    handlers.insert({(unsigned char)SettingsAction::SET_PLAYER_NAME, make_unique<SetPlayerName>(settings)});
    handlers.insert({(unsigned char)SettingsAction::SET_PLAYER_COLOR, make_unique<SetPlayerColor>(settings)});
    handlers.insert({(unsigned char)SettingsAction::SET_TEAMS, make_unique<SetTeams>(settings)});
    handlers.insert({(unsigned char)SettingsAction::ADD_TEAM, make_unique<AddTeam>(settings)});
    handlers.insert({(unsigned char)SettingsAction::REMOVE_TEAM, make_unique<RemoveTeam>(settings)});
    handlers.insert({(unsigned char)SettingsAction::SET_PLAYER_TEAM, make_unique<SetPlayerTeam>(settings)});
    handlers.insert({(unsigned char)SettingsAction::SET_TEAM_NAME, make_unique<SetTeamName>(settings)});
    handlers.insert({(unsigned char)SettingsAction::SET_ALLOWED_UPGRADE, make_unique<SetAllowedUpgrade>(settings)});
    handlers.insert({(unsigned char)SettingsAction::SET_WIN_CRITERION, make_unique<SetWinCriterion>(settings)});
    handlers.insert({(unsigned char)SettingsAction::SET_SCORING_METHOD, make_unique<SetScoringMethod>(settings)});
    handlers.insert({(unsigned char)SettingsAction::SET_WIN_AMOUNT, make_unique<SetWinAmount>(settings)});
    handlers.insert({(unsigned char)SettingsAction::SET_TIE_BREAK, make_unique<SetTieBreak>(settings)});
    handlers.insert({(unsigned char)SettingsAction::SET_READY, make_unique<SetReady>(settings)});
    handlers.insert({(unsigned char)SettingsAction::START_COUNTDOWN, make_unique<StartCountDown>(settings)});
    handlers.insert({(unsigned char)SettingsAction::START_GAME, make_unique<StartGame>(settings)});
    return handlers;
}

SettingsServerPeer::SettingsServerPeer(Peer& peer, GameSettingsManager& manager) :
    peer(peer),
    manager(manager),
    settings(manager.create_peer()),
    router(create_handlers(settings)) {
    
    settings->add_observer(this);
}
    
SettingsServerPeer::~SettingsServerPeer(){
    settings->remove_observer(this);
    manager.remove_peer(settings);
}

void SettingsServerPeer::handle_message(istream& input){
    router.handle_message(input);
}

void SettingsServerPeer::send(const string& packet){
    peer.send((channel_id_t)ChannelId::MAIN, packet, true);
}

void SettingsServerPeer::init(const GameSettings& settings){
    ostringstream packet;
    serialize_value(packet, (unsigned char)MessageType::SETTINGS);
    serialize_value(packet, (unsigned char)SettingsEvent::INIT);
    serialize_value(packet, settings);

    send(packet.str());
}

void SettingsServerPeer::on_player_added(int team, int color){
    ostringstream packet;
    serialize_value(packet, (unsigned char)MessageType::SETTINGS);
    serialize_value(packet, (unsigned char)SettingsEvent::ON_PLAYER_ADDED);
    serialize_value(packet, team);
    serialize_value(packet, color);

    send(packet.str());
}
void SettingsServerPeer::on_player_removed(int player){
    ostringstream packet;
    serialize_value(packet, (unsigned char)MessageType::SETTINGS);
    serialize_value(packet, (unsigned char)SettingsEvent::ON_PLAYER_REMOVED);
    serialize_value(packet, player);

    send(packet.str());
}
void SettingsServerPeer::on_player_indexed(int index, int player){
    ostringstream packet;
    serialize_value(packet, (unsigned char)MessageType::SETTINGS);
    serialize_value(packet, (unsigned char)SettingsEvent::ON_PLAYER_INDEXED);
    serialize_value(packet, index);
    serialize_value(packet, player);

    send(packet.str());
}

void SettingsServerPeer::on_player_name_changed(int player, string name){
    ostringstream packet;
    serialize_value(packet, (unsigned char)MessageType::SETTINGS);
    serialize_value(packet, (unsigned char)SettingsEvent::ON_PLAYER_NAME_CHANGED);
    serialize_value(packet, player);
    serialize_value(packet, name);

    send(packet.str());
}
void SettingsServerPeer::on_player_color_changed(int player, int color){
    ostringstream packet;
    serialize_value(packet, (unsigned char)MessageType::SETTINGS);
    serialize_value(packet, (unsigned char)SettingsEvent::ON_PLAYER_COLOR_CHANGED);
    serialize_value(packet, player);
    serialize_value(packet, color);

    send(packet.str());
}

void SettingsServerPeer::on_teams_changed(bool using_teams){
    ostringstream packet;
    serialize_value(packet, (unsigned char)MessageType::SETTINGS);
    serialize_value(packet, (unsigned char)SettingsEvent::ON_TEAMS_CHANGED);
    serialize_value(packet, using_teams);

    send(packet.str());
}
void SettingsServerPeer::on_team_added(){
    ostringstream packet;
    serialize_value(packet, (unsigned char)MessageType::SETTINGS);
    serialize_value(packet, (unsigned char)SettingsEvent::ON_TEAM_ADDED);

    send(packet.str());
}
void SettingsServerPeer::on_team_removed(int team_num){
    ostringstream packet;
    serialize_value(packet, (unsigned char)MessageType::SETTINGS);
    serialize_value(packet, (unsigned char)SettingsEvent::ON_TEAM_REMOVED);
    serialize_value(packet, team_num);

    send(packet.str());
}
void SettingsServerPeer::on_player_team_changed(int player, int team){
    ostringstream packet;
    serialize_value(packet, (unsigned char)MessageType::SETTINGS);
    serialize_value(packet, (unsigned char)SettingsEvent::ON_PLAYER_TEAM_CHANGED);
    serialize_value(packet, player);
    serialize_value(packet, team);

    send(packet.str());
}

void SettingsServerPeer::on_team_name_changed(int team, string name){
    ostringstream packet;
    serialize_value(packet, (unsigned char)MessageType::SETTINGS);
    serialize_value(packet, (unsigned char)SettingsEvent::ON_TEAM_NAME_CHANGED);
    serialize_value(packet, team);
    serialize_value(packet, name);

    send(packet.str());
}

void SettingsServerPeer::on_upgrade_changed(Upgrade::Type upgrade, bool allowed){
    ostringstream packet;
    serialize_value(packet, (unsigned char)MessageType::SETTINGS);
    serialize_value(packet, (unsigned char)SettingsEvent::ON_UPGRADE_CHANGED);
    serialize_value(packet, upgrade);
    serialize_value(packet, allowed);

    send(packet.str());
}

void SettingsServerPeer::on_scoring_method_changed(ScoringMethod method){
    ostringstream packet;
    serialize_value(packet, (unsigned char)MessageType::SETTINGS);
    serialize_value(packet, (unsigned char)SettingsEvent::ON_SCORING_METHOD_CHANGED);
    serialize_value(packet, method);

    send(packet.str());
}
void SettingsServerPeer::on_win_criterion_changed(WinCriterion criterion){
    ostringstream packet;
    serialize_value(packet, (unsigned char)MessageType::SETTINGS);
    serialize_value(packet, (unsigned char)SettingsEvent::ON_WIN_CRITERION_CHANGED);
    serialize_value(packet, criterion);

    send(packet.str());
}
void SettingsServerPeer::on_win_amount_changed(int amount){
    ostringstream packet;
    serialize_value(packet, (unsigned char)MessageType::SETTINGS);
    serialize_value(packet, (unsigned char)SettingsEvent::ON_WIN_AMOUNT_CHANGED);
    serialize_value(packet, amount);

    send(packet.str());
}
void SettingsServerPeer::on_tie_break_changed(int threshold){
    ostringstream packet;
    serialize_value(packet, (unsigned char)MessageType::SETTINGS);
    serialize_value(packet, (unsigned char)SettingsEvent::ON_TIE_BREAK_CHANGED);
    serialize_value(packet, threshold);

    send(packet.str());
}

void SettingsServerPeer::set_host_player(int player){
    ostringstream packet;
    serialize_value(packet, (unsigned char)MessageType::SETTINGS);
    serialize_value(packet, (unsigned char)SettingsEvent::SET_HOST_PLAYER);
    serialize_value(packet, player);

    send(packet.str());
}
void SettingsServerPeer::set_host(){
    ostringstream packet;
    serialize_value(packet, (unsigned char)MessageType::SETTINGS);
    serialize_value(packet, (unsigned char)SettingsEvent::SET_HOST);

    send(packet.str());
}

void SettingsServerPeer::on_player_ready(int player, bool is_ready){
    ostringstream packet;
    serialize_value(packet, (unsigned char)MessageType::SETTINGS);
    serialize_value(packet, (unsigned char)SettingsEvent::ON_PLAYER_READY);
    serialize_value(packet, player);
    serialize_value(packet, is_ready);

    send(packet.str());
}
void SettingsServerPeer::on_reset_all_ready(){
    ostringstream packet;
    serialize_value(packet, (unsigned char)MessageType::SETTINGS);
    serialize_value(packet, (unsigned char)SettingsEvent::ON_RESET_ALL_READY);

    send(packet.str());
}
void SettingsServerPeer::on_countdown_started(){
    ostringstream packet;
    serialize_value(packet, (unsigned char)MessageType::SETTINGS);
    serialize_value(packet, (unsigned char)SettingsEvent::ON_COUNTDOWN_STARTED);

    send(packet.str());
}
void SettingsServerPeer::on_game_started(){
    ostringstream packet;
    serialize_value(packet, (unsigned char)MessageType::SETTINGS);
    serialize_value(packet, (unsigned char)SettingsEvent::ON_GAME_STARTED);

    send(packet.str());
}
