#pragma once
#include <mutex>
#include <queue>
#include <rtc/rtc.hpp>
#include <string>

// A WebSocket connection to the multiplayer relay (server/relay.py).
// The same code builds on desktop (libdatachannel) and on the web (datachannel-wasm).
//
// Received messages wait in an inbox until the game takes them out with take_message().
class Network {
  public:
    // Starts connecting and returns at once; is_open() becomes true once connected.
    // Call it only once.
    void connect(const std::string &url);

    bool is_open() const;

    // True once connecting has failed or the connection has ended.
    bool is_closed() const;

    // Returns false if the message couldn't be sent, e.g. when not connected.
    bool send(const std::string &text);

    // True if a received message is waiting to be taken.
    bool has_message();

    // Removes the oldest waiting message and returns it. Check has_message() first.
    std::string take_message();

  private:
    // Needed because on desktop, the library adds messages from another thread
    std::mutex m_inbox_mutex;
    std::queue<std::string> m_inbox;

    // Declared last so it's destroyed first: destroying it stops its callbacks,
    // which use the inbox above.
    rtc::WebSocket m_websocket;
};
