#include <iostream>

#include "game_controller.hpp"

/**
 * @brief Processes text input to add players to the game.
 * 
 * Reads a full line from standard input (std::cin) and passes it to
 * the add_player function to parse and create players.
 */
void GameController::process_read_input() {
    std::string line;
    std::getline(std::cin, line);
    add_player(line);
}

/**
 * @brief Processes the player's choice during their turn.
 * 
 * Reads a line from standard input and interprets the first character as the player's choice.
 * If the line is empty, interprets it as ' ' (space), representing an Enter key press.
 * 
 * @note Calls handle_player_choice to handle the selected action.
 */
void GameController::process_read_input_choice() {
    std::string input;
    std::getline(std::cin, input);

    char escolha = input.empty() ? ' ' : input[0]; // space = Enter
    handle_player_choice(escolha);
}

/**
 * @brief Processes input to confirm if the player wants to quit the game.
 * 
 * Reads a line from standard input and interprets the first character.
 * If it is 'y' or 'Y', calls handle_quit() to perform the quitting action.
 */
void GameController::process_read_input_quit() {
    std::string line;
    std::getline(std::cin, line);
    char r = line.empty() ? 'n' : line[0];

    if (r == 'y' or r == 'Y') {
        handle_quit();
    }
}

/**
 * @brief Waits for the user to press Enter to advance the game state.
 * 
 * Reads a line from standard input to pause the flow.
 * After Enter is pressed, changes the current state depending on the game's current state:
 * - From WAIT_START to PLAYING.
 * - From TIE_BREAK to PLAYING if all players are on the same turn.
 */
void GameController::process_wait_for_enter() {
    std::string input;
    std::getline(std::cin, input);

    if (current_state == turnStates::WAIT_START) {
        current_state = turnStates::PLAYING;
    } else if (current_state == turnStates::TIE_BREAK) {
        if (all_players_same_turn()) {
            current_state = turnStates::PLAYING;
        }
    }
}
