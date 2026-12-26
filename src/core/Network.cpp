#include "Network.h"
#include <exception>

void Network::connect(const std::string &url) {
    m_websocket.onMessage(
        [](rtc::binary) {
            // The relay only sends text, so binary messages are ignored
        },
        [this](std::string text) {
            // Runs on the library's thread on desktop
            std::lock_guard<std::mutex> lock(m_inbox_mutex);
            m_inbox.push_back(text);
        });
    m_websocket.open(url);
}

bool Network::is_open() const {
    return m_websocket.isOpen();
}

bool Network::is_closed() const {
    return m_websocket.isClosed();
}

bool Network::send(const std::string &text) {
    // When not connected, desktop throws and the web returns false; this makes both return false
    try {
        return m_websocket.send(text);
    } catch (const std::exception &) {
        return false;
    }
}

std::vector<std::string> Network::poll_messages() {
    std::lock_guard<std::mutex> lock(m_inbox_mutex);
    std::vector<std::string> messages = m_inbox;
    m_inbox.clear();
    return messages;
}
