#include "game_controller.hpp"
#include "player.hpp"
#include "turn.hpp"

#include <algorithm>
#include <random>
#include <sstream>

/**
 * @brief Adds players from a line of text with names separated by commas.
 * 
 * Parses the string `line`, splits names by the ',' character, trims extra spaces,
 * creates `player` objects, and adds them to the players vector up to the `max_players` limit.
 * Shuffles the order of players after registration.
 * 
 * If the line is empty, ends the game by changing the state to END.
 * 
 * @param line String containing player names separated by commas.
 */
void GameController::add_player(std::string line) {
    if (line.empty()) {
        current_state = turnStates::END;
        return;
    }
    players.clear();

    std::istringstream ss(line);
    std::string name;
    size_t i{};

    while (std::getline(ss, name, ',') && i < max_players) {
        trim(name);
        if (!name.empty()) {
            push_back_player(player(name, i));
            ++i;
        }
    }

    c_player = players;

    std::random_device rd;
    std::mt19937 g(rd());
    std::shuffle(players.begin(), players.end(), g);

    card.resize(players.size(), 0);
}

/**
 * @brief Handles the player's choice during their turn.
 * 
 * Interprets the character `choice` that represents the player's action:
 * - Space (' '): starts rolling dice.
 * - 'Q' or 'q': player wants to quit.
 * - 'H' or 'h': player decides to hold and end the turn.
 * 
 * @param choice Character representing the player's selected option.
 */
void GameController::handle_player_choice(char escolha) {
    if (players.size() > 1) {
        switch (escolha) {
            case ' ':
                current_state = turnStates::ROLLING;
                break;
            case 'Q':
            case 'q':
                current_state = turnStates::QUITTING;
                break;
            case 'H':
            case 'h':
                finish_turn();
                break;
        }
        escolha = ' ';
    }
}

/**
 * @brief Performs the dice rolling for the current player.
 * 
 * Draws dice from the bag to have three dice in play (including footprint dice).
 * Rolls each die, updates the player's turn state (brains, shots, footprints),
 * and updates the faces of the rolled dice.
 * 
 * At the end, checks if the player lost the turn by accumulating 3 shots.
 */
void GameController::handle_rolling() {
    player& p = players.front();
    turn& c = p.get_turn();

    std::vector<ZDie> dice_for_r = c.get_dice_f();
    c.clear_f();

    while (dice_for_r.size() < 3 and dice_bag.get_size() > 0) {
        auto new_dice_r = dice_bag.draw_faces(1);
        if (not(new_dice_r.empty())) {
            dice_for_r.push_back(new_dice_r[0]);
        }
    }

    if (dice_bag.get_size() == 0) {
        dice_bag.return_all_dice();
    }

    if (not(dice_for_r.empty())) {
        for (auto& dice : dice_for_r) {
            char result = dice.roll();
            DiceToFace d;

            switch (result) {
                case 'b':
                    c.add_brains();
                    d = {map_faces_to_type[dice.get_faces()], FaceType::BRAIN};
                    break;
                case 's':
                    c.add_shots();
                    d = {map_faces_to_type[dice.get_faces()], FaceType::SHOT};
                    break;
                case 'f':
                    c.add_fuga();
                    c.add_dice_f(dice);
                    d = {map_faces_to_type[dice.get_faces()], FaceType::FOOTPRINT};
                    break;
            }
            c.add_face(d);
        }
    }

    handle_lose();
}

/**
 * @brief Checks if the current player lost the turn due to accumulated shots.
 * 
 * If the number of shots is 3 or more, the state changes to LOSE_TURN.
 * Otherwise, the state returns to PLAYING to continue the play.
 */
void GameController::handle_lose() {
    player& p = players.front();
    turn& c = p.get_turn();

    if (c.get_shots() >= 3) {
        current_state = turnStates::LOSE_TURN;
    } else {
        current_state = turnStates::PLAYING;
    }
}

/**
 * @brief Processes the action of a player quitting the game.
 * 
 * Removes the current player from the list. If only one player remains, ends the game.
 * Otherwise, proceeds to end the turn.
 */
void GameController::handle_quit() {
    players.erase(players.begin());
    if (players.size() == 1) {
        current_state = turnStates::END;
    } else {
        current_state = turnStates::END_TURN;
    }
}

/**
 * @brief Advances to the next player.
 * 
 * Rotates the players vector so that the next player is at the front.
 * Updates the count of players who have played; if all have played, finishes the turn.
 * Otherwise, returns to the PLAYING state.
 */
void GameController::handle_next_player() {
    std::rotate(players.begin(), players.begin() + 1, players.end());
    played++;
    if (played >= players.size()) {
        finish_turn();
    } else {
        current_state = turnStates::PLAYING;
    }
}
