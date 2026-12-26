#pragma once
#include "GameObject.h"
#include "core/Network.h"
#include <string>

// Holds the connection to the partner. It exists only when playing online, and it
// outlives the lobby, because closing the connection ends the match.
struct MultiplayerSession : public GameObject {
    Network m_network;
    std::string m_room_code; // Set once both players are in

    MultiplayerSession() {
        m_obj_name = "MultiplayerSession";
        m_network.connect("ws://localhost:8765");
    }
};
