#pragma once
#include "Attack_Manager_Base_Class.h"
#include "GameObject.h"
#include "Turn.h"
#include <string>

struct GameManager : public GameObject {
  public:
    GameManager();

    Turn m_current_turn = Turn::PlayerTurn;
    int m_current_attack_idx = 0;

    // True from when this player presses Enter until the attack starts
    bool m_i_am_ready = false;

    // The newest attack the partner said they're ready for, or -1 if none yet.
    // It can be ahead of m_current_attack_idx if this game was paused, e.g. on a phone that
    // switched to another app.
    int m_partner_ready_for_attack_idx = -1;

    // Set once the relay says "partner left"
    bool m_partner_left = false;

    // The last "heart ..." message sent to the partner, to avoid sending the same one again
    std::string m_last_heart_message;

    // The same for "shield ..." and "hp ..." messages
    std::string m_last_shield_message;
    std::string m_last_hp_message;

    void update() override;
    void render() override;

  private:
    bool is_playing_online();
    void send_ready_to_partner();
    void send_heart_to_partner();
    void send_shield_to_partner();
    void send_hp_to_partner();
    void read_partner_messages();
    void start_attack();
    void use_same_random_numbers_as_partner();
    void play_attack(int attack_idx);
    Attack_Manager_Base_Class *find_attack_manager();
};
