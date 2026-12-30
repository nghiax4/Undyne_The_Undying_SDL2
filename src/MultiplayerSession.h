#pragma once
#include "GameObject.h"
#include "core/Network.h"
#include <string>

// Holds the connection to the partner. It exists only when playing online, and it
// outlives the lobby, because closing the connection ends the match.
struct MultiplayerSession : public GameObject {
    Network m_network;

    // Set once both players are in
    std::string m_room_code;
    bool m_i_created_the_room = false;

    MultiplayerSession() {
        m_obj_name = "MultiplayerSession";
        // To test with a relay on this computer instead, use "ws://localhost:8765"
        m_network.connect("wss://undyne-relay.duckdns.org:443");
    }
};
