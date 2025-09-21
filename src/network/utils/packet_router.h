#ifndef _PACKET_ROUTER_H
#define _PACKET_ROUTER_H

#include <iostream>
#include <memory>
#include <map>

using namespace std;

class PacketHandler{
public:
    virtual ~PacketHandler() {}
    virtual void handle_message(istream& input) = 0;
};

class PacketRouter : public PacketHandler{
    const map<unsigned char, unique_ptr<PacketHandler>> handlers;
public:
    PacketRouter(map<unsigned char, unique_ptr<PacketHandler>>&& handlers);

    void handle_message(istream& input);
};

#endif
