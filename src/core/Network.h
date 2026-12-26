#pragma once
#include <mutex>
#include <rtc/rtc.hpp>
#include <string>
#include <vector>

// A WebSocket connection to the multiplayer relay (server/relay.py).
// The same code builds on desktop (libdatachannel) and on the web (datachannel-wasm).
//
// On desktop, messages arrive on the library's own thread, so they wait in an inbox
// until the frame loop collects them with poll_messages().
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

    // Returns every message received since the last call, oldest first.
    std::vector<std::string> poll_messages();

  private:
    std::mutex m_inbox_mutex;
    std::vector<std::string> m_inbox;

    // Declared last so it's destroyed first: destroying it stops its callbacks,
    // which use the inbox above.
    rtc::WebSocket m_websocket;
};
