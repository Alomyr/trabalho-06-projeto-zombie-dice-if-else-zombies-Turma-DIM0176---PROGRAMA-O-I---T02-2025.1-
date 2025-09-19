#include <algorithm>
#include "game_controller.hpp"
#include "player.hpp"
#include "turn.hpp"
/** @name Turn Increment Functions */
///@{

/**
 * @brief Adds brains to the total accumulated in the current turn.
 * 
 * Increments the `brains_turn` counter, which tracks the number of brains collected
 * by the player during the current round.
 * 
 * @param b Number of brains obtained in the current roll.
 */
void GameController::add_brain_turn(int b){
    brains_turn += b;
}

/**
 * @brief Adds escapes to the total accumulated in the current turn.
 * 
 * Increments the `leaks_turn` counter, representing the number of escaped victims (dice).
 * This value affects the player's decision to continue rolling or stop.
 * 
 * @param f Number of escapes obtained in the current roll.
 */
void GameController::add_fuga_turn(int f){
    leaks_turn += f;
}

/**
 * @brief Adds shots to the total accumulated in the current turn.
 * 
 * Increments the `shots_turn` counter, representing the number of shots taken
 * by the player in the current turn. Reaching 3 shots ends the turn and cancels collected brains.
 * 
 * @param s Number of shots obtained in the current roll.
 */
void GameController::add_shots_turn(int s){
    shots_turn += s;
}

/**
 * @brief Clears the list of escape dice for the current turn.
 * 
 * Empties the `dice_fuga` vector, which stores the dice representing escapes during the current turn.
 * Should be called at the end of the turn or when resetting the escape state.
 */
void turn::clear_f(){
    dice_fuga.clear();
}

///@}
/** @name Player Vector Functions Controlled by the Game */
///@{

/**
 * @brief Adds a player to the list of active players.
 * 
 * Inserts a new `player` object into the internal `players` vector,
 * which holds all players participating in the current game.
 * 
 * @param p Constant reference to the player to be added.
 */
void GameController::push_back_player(const player& p) {
    players.push_back(p);
}

/**
 * @brief Returns the number of players currently registered in the game.
 * 
 * Accesses the internal `players` vector and returns its size,
 * representing how many players have been added so far.
 * 
 * @return std::size_t Total number of registered players.
 */
std::size_t GameController::get_player_count() {
    return players.size();
}

///@}
///@name Turn Checkers and Resets
///@{

/**
 * @brief Checks if all players are on the same turn count.
 * 
 * Returns true if all players have completed the same number of turns.
 * Useful for round control or special state transitions.
 * 
 * @return true If all players have the same number of turns.
 * @return false Otherwise.
 */
bool GameController::all_players_same_turn() const {
    if (players.empty()) return true;
    std::size_t turns = players[0].get_n_turns();
    for (const auto& p : players) {
        if (p.get_n_turns() != turns) return false;
    }
    return true;
}

/**
 * @brief Resets the turn counters for the next player's turn.
 * 
 * Sets shots, brains, and escapes back to zero for the current turn.
 */
void GameController::reset_turn() {
    shots_turn = 0;
    brains_turn = 0;
    leaks_turn = 0;
}

/**
 * @brief Resets only the escape counter for the current turn.
 */
void GameController::reset_fugas() {
    leaks_turn = 0;
}

/**
 * @brief Finalizes the current player's turn and prepares the next.
 * 
 * Returns all dice to the bag, updates the player's score on the board,
 * increments their turn count, and rotates the player list.
 * Also handles final round logic and state transitions.
 */
void GameController::finish_turn() {
    dice_bag.return_all_dice();

    player& p = players.front();
    std::size_t player_idx = p.get_id();

    card[player_idx] += p.get_turn().get_brains();
    p.get_turn().reset();   
    p.update_turns();     

    std::rotate(players.begin(), players.begin() + 1, players.end());
    played++;

    if (!rodada_final and has_winner()) {
        rodada_final = true;
    }

    if (rodada_final and all_players_same_turn()) {
        evaluate_winner();
    }

    if (not(current_state == turnStates::END) and not(current_state == turnStates::TIE_BREAK)) {
        current_state = turnStates::PLAYING;
    }
}

///@}
///@name Tie and Winner Handling
///@{

/**
 * @brief Handles tie situations after a turn.
 * 
 * If there is a winner, evaluates the winner.
 * Otherwise, resets the turn and continues the game.
 */
void GameController::tie() {
    if (has_winner()) {
        evaluate_winner();
    } else {
        reset_turn();
        current_state = turnStates::PLAYING;
    }
}

/**
 * @brief Manages tie-break logic between players.
 * 
 * If a tie exists, changes the game state to `TIE_BREAK`.
 * Otherwise, continues the game normally.
 */
void GameController::tie_break() {
    if (!has_winner()) {
        current_state = turnStates::PLAYING;
        return;
    }

    int max_score = *std::max_element(card.begin(), card.end());
    int count_max = std::count(card.begin(), card.end(), max_score);

    if (count_max == 1) {
        current_state = turnStates::PLAYING;
        return;
    }

    if (max_score < brains_to_win) {
        current_state = turnStates::PLAYING;
        return;
    }

    current_state = turnStates::TIE_BREAK;
}

/**
 * @brief Checks if any player has reached the required winning score.
 * 
 * @return true If at least one player reached or exceeded `brains_to_win`.
 * @return false Otherwise.
 */
bool GameController::has_winner() const {
    for (std::size_t i = 0; i < card.size(); ++i) {
        if (card[i] >= brains_to_win) {
            return true;
        }
    }
    return false;
}

/**
 * @brief Evaluates players to determine the game winner.
 * 
 * Checks the highest score, handles ties, and updates the game state
 * for tie-breaks or ending the game as needed.
 */
void GameController::evaluate_winner() {
    int max_score = *std::max_element(card.begin(), card.end());

    std::vector<std::size_t> top_players;
    for (std::size_t i = 0; i < card.size(); ++i) {
        if (card[i] == max_score) {
            top_players.push_back(i);
        }
    }

    if (max_score >= brains_to_win) {
        if (top_players.size() == 1) {
            // Single winner
            std::size_t winner_idx = top_players[0];
            current_state = turnStates::END;
            return;
        } else {
            // Tie-break
            if (has_winner()) {
                c_player = players;
                std::vector<player> tied_players;
                for (std::size_t idx : top_players) {
                    tied_players.push_back(players[idx]);
                }

                players = tied_players;

                current_state = turnStates::TIE_BREAK;
                return;
            } else {
                int new_max = *std::max_element(card.begin(), card.end());

                std::vector<std::size_t> still_tied;
                for (std::size_t i = 0; i < card.size(); ++i) {
                    if (card[i] == new_max) {
                        still_tied.push_back(i);
                    }
                }

                if (still_tied.size() == 1) {
                    std::size_t winner_idx = still_tied[0];
                    current_state = turnStates::END;
                    return;
                } else {
                    std::vector<player> refined_players;
                    for (std::size_t idx : still_tied) {
                        refined_players.push_back(players[idx]);
                    }

                    players = refined_players;
                    card.clear();
                    card.resize(players.size(), 0);

                    current_state = turnStates::TIE_BREAK;
                    return;
                }
            }
        }
    }

    current_state = turnStates::PLAYING;
}

///@}
///@name Turn Class - Escape Dice Management
///@{

/**
 * @brief Adds a die to the turn's escape dice list.
 * 
 * @param df Die (ZDie) representing an escape event.
 */
void turn::add_dice_f(const ZDie& df) {
    dice_fuga.push_back(df);
}

/**
 * @brief Returns a reference to the turn's escape dice vector.
 * 
 * Allows access to the dice representing escapes collected during the turn.
 * 
 * @return std::vector<ZDie>& Reference to the escape dice vector.
 */
std::vector<ZDie>& turn::get_dice_f() {
    return dice_fuga;
}

///@}
