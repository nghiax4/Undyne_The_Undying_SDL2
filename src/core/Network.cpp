#include "Network.h"
#include <cassert>
#include <exception>

void Network::connect(const std::string &url) {
    m_websocket.onMessage(
        [](rtc::binary) {
            // The relay only sends text, so binary messages are ignored
        },
        [this](std::string text) {
            // Runs on the library's thread on desktop
            std::lock_guard<std::mutex> lock(m_inbox_mutex);
            m_inbox.push(text);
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

bool Network::has_message() {
    std::lock_guard<std::mutex> lock(m_inbox_mutex);
    return !m_inbox.empty();
}

std::string Network::take_message() {
    std::lock_guard<std::mutex> lock(m_inbox_mutex);
    assert(!m_inbox.empty());
    std::string message = m_inbox.front();
    m_inbox.pop();
    return message;
}
