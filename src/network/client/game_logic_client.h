#ifndef _GAME_LOGIC_CLIENT
#define _GAME_LOGIC_CLIENT

#include "../utils/client.h"
#include "../utils/packet_router.h"

#include "../../game/interface/game_observer_hub.h"
#include "../../game/interface/player_interface.h"

class GameLogicClient : private GameObserverHub{
    Client& client;

    void init_observer(GameObserver* observer);
    GameObserver& as_observer();
public:
    GameLogicClient(Client& client);
    unique_ptr<PacketHandler> create_handler();
    
    vector<unique_ptr<PlayerInterface>> link_game(GameObserver& observer, vector<PlayerInterface*> players);
    void unlink_game(GameObserver& observer);
};

#endif
