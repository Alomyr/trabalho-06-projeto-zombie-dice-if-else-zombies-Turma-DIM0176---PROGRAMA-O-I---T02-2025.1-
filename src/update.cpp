#include "game_controller.hpp"

/**
 * @brief Updates the state after reading players' input.
 * 
 * Checks if the player list is empty, ending the game if it is.
 * If there is only one player, changes the state to EMPTY_INPUT.
 */
void GameController::update_read_input() {
    if (players.empty()) {
        current_state = turnStates::END;
        return;
    }
    if (players.size() == 1) {
        current_state = turnStates::EMPTY_INPUT;
    }
}

/**
 * @brief Updates the state during the game turn.
 * 
 * If the state is ROLLING, performs the rolling handling and returns to PLAYING.
 * If the state is END, does nothing.
 * Otherwise, maintains the PLAYING state.
 */
void GameController::update_playing() {
    if (current_state == turnStates::ROLLING) {
        handle_rolling();
        current_state = turnStates::PLAYING;
    } else if (current_state == turnStates::END) {
        // No action needed
    } else {
        current_state = turnStates::PLAYING;
    }
}

/**
 * @brief Updates the state after the turn ends.
 * 
 * Resets the turn counters. If fewer than two players remain, ends the game.
 * Otherwise, returns to PLAYING state for the next turn.
 */
void GameController::update_turn_end() {
    reset_turn();
    if (players.size() < 2) {
        current_state = turnStates::END;
    } else {
        current_state = turnStates::PLAYING;
    }
}

/**
 * @brief Updates the state at the end of the game.
 * 
 * If more than one player remains, calls the tie-breaking function.
 * Otherwise, ends the game by calling game_over().
 */
void GameController::update_end_game() {
    if (players.size() > 1) {
        tie();
    } else {
        game_over();
    }
}

/**
 * @brief Evaluates the result of the last roll.
 * 
 * Checks if the current player received 3 or more shots, indicating loss of turn.
 * If so, changes the state to LOSE_TURN; otherwise, keeps PLAYING.
 */
void GameController::update_evaluate__roll() {
    player& p = players.front();
    turn& c = p.get_turn();

    if (c.get_shots() >= 3) {
        current_state = turnStates::LOSE_TURN;
    } else {
        current_state = turnStates::PLAYING;
    }
}

/**
 * @brief Updates the state when the player loses the turn.
 * 
 * Resets the current turn data, finishes the turn, and changes state to PLAYING
 * so the next player can play.
 */
void GameController::update_lose_turn() {
    player& p = players.front();
    p.get_turn().reset();
    finish_turn();
    current_state = turnStates::PLAYING;
}
