#include "network/utils/network.h"
#include "network/server/game_server.h"

#include <iostream>
#include <stdlib.h>
#include <time.h>

enum class StatusCode: int{
    INIT_ENET = 0x70,
    NETWORK_ERROR = 0x71,
};

static const int INTERVAL = 100;

int main(int argc, char** argv){
	srand(time(NULL));

	if(enet_initialize() != 0){
		cerr << "Error while initializing enet" << endl;
		return (int)StatusCode::INIT_ENET;
	}
	atexit(enet_deinitialize);
    
    cout << get_device_hostname() << endl;
    
    GameServer().serve(INTERVAL);

    return (int)StatusCode::NETWORK_ERROR;
}