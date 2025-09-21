#include "packet_router.h"

#include "../../utils/serialization.h"

PacketRouter::PacketRouter(map<unsigned char, unique_ptr<PacketHandler>>&& handlers) : handlers(move(handlers)) {}

void PacketRouter::handle_message(istream& input){
    auto id = deserialize_value<unsigned char>(input);
    handlers.at(id)->handle_message(input);
}
