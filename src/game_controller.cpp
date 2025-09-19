#include "game_controller.hpp"
#include "zdie.hpp"

#include <vector>
#include <iostream>
#include <filesystem>
#include <fstream>
namespace fs = std::filesystem;

int GameController::m_turn = 0;

/**
 * @brief Constructs a GameController object with default values.
 * 
 * @details Initializes the game state to `START`, creates empty player vectors,
 * and sets up an empty dice bag.
 */
GameController::GameController()
    : current_state(turnStates::START),
      card(),
      players(),
      c_player(),
      dice_bag(std::vector<ZDie>{})
{}

/**
 * @brief Parses the configuration file provided as a command-line argument.
 * 
 * @param argc Number of arguments.
 * @param argv Array of argument strings.
 * 
 * @details If no config file is provided, default values are used.
 * If a valid file is given, the function reads settings under [Game] and [Dice] sections.
 * It updates attributes like dice counts, win conditions, and die face definitions.
 * Lines with invalid format or content are ignored. Comments after `#` are stripped.
 */
void GameController::parse_config(int argc, char** argv) {
    if (argc == 1) return;

    fs::path path = argv[1];

    if (not(fs::exists(path)) or not(fs::is_regular_file(path))) {
        std::ostringstream out;

        out << "Sorry, unable to read \"" << std::string(argv[1]) << "\".\n";
        out << "Using default game settings...\n\n";

        std::cout << out.str();

        return;
    }
    
    std::ifstream file(argv[1]);
    std::string line;

    bool game_session = false, dice_session = false;

    while (std::getline(file, line)) {
        if (line.empty()) continue;

        trim(line);
        remove_comment(line);

        if (line == "[Game]") {
            game_session = true;
            dice_session = false;
            continue;
        } else if (line == "[Dice]") {
            game_session = false;
            dice_session = true;
            continue;
        }
        
        std::vector<std::string> pieces = tokenizer(line, "=");

        if (pieces.size() != 2) continue;
        for (auto& piece : pieces) trim(piece);

        if (game_session) {
            if (not(is_valid_int(pieces[1]))) continue;

            if (pieces[0] == "weak_dice") {
                n_weak_dice = stoi(pieces[1]);
            } else if (pieces[0] == "strong_dice") {
                n_strong_dice = stoi(pieces[1]);
            } else if (pieces[0] == "tough_dice") {
                n_tough_dice = stoi(pieces[1]);
            } else if (pieces[0] == "max_players") {
                max_players = stoi(pieces[1]);
            } else if (pieces[0] == "brains_to_win") {
                brains_to_win = stoi(pieces[1]);
            } else if (pieces[0] == "max_turns") {
                max_turns = stoi(pieces[1]);
            }
        }

        if (dice_session) {
            if (not(are_valid_faces(pieces[1]))) continue;

            pieces[1].erase(0, 1);
            pieces[1].pop_back(); 

            if (pieces[0] == "weak_die_faces") {
                weak_die_faces = pieces[1];
            } else if (pieces[0] == "strong_die_faces") {
                strong_die_faces = pieces[1];
            } else if (pieces[0] == "tough_die_faces") {
                tough_die_faces = pieces[1];
            }
        }
    }
}

/**
 * @brief Initializes the dice bag with the configured number and type of dice.
 * 
 * @details Creates the set of dice (weak, strong, tough) based on the values
 * previously loaded from the configuration. These dice are stored in the DiceBag
 * and will be used during gameplay.
 */
void GameController::initialize_dice_bag() {
    std::vector<ZDie> dados;

    for (int i = 0; i < n_weak_dice; ++i) {
        dados.emplace_back(weak_die_faces);
    }
    for (int i = 0; i < n_strong_dice; ++i) {
        dados.emplace_back(strong_die_faces);
    }
    for (int i = 0; i < n_tough_dice; ++i) {
        dados.emplace_back(tough_die_faces);
    }

    dice_bag = DiceBag(dados);
}

/**
* @brief Processes events and user inputs according to the current game state.
* 
* This function is responsible for capturing and handling player inputs (such as keystrokes)
* based on the current game state (`current_state`). It is used to respond to interactions during
* different phases of the Zombie Dice game, such as player insertion, play decisions, or starting
* the game.
* 
* @note This function should be called constantly in the main game loop, together with
* `GameController::update()`, to ensure proper response to player actions.
* 
* @details Behavior by state:
* - `READ_PLAYERS`: Reads player names or identifiers (via `process_read_input()`).
* - `PLAYING`: Reads player decisions (roll, stop, etc.) during the turn (via `process_read_input_choice()`). * - `QUITTING`: Processes input related to quitting or leaving the game (via `process_read_input_quit()`).
* - `WAIT_START`: Waits for the player to press Enter or take an action to start the game (via `process_wait_for_enter()`).
* - `TIE_BREAK`: Handles input in case of a tie (reuses `process_wait_for_enter()` for now).
* 
*/
void GameController::process_events(){
    switch (current_state) {
        case turnStates::READ_PLAYERS:
            process_read_input();
            break;
        case turnStates::PLAYING:
            process_read_input_choice();
            break;
        case turnStates::QUITTING:
            process_read_input_quit();
            break;
        case turnStates::WAIT_START:
            process_wait_for_enter();
            break;
        case turnStates::TIE_BREAK:
            process_wait_for_enter();
            break;
        default:
            break;
    }
}

/**
* @brief Updates the current game state based on the turn state machine.
* 
* This function implements the main state machine logic responsible for
* controlling the flow of the Zombie Dice game. With each call, it evaluates the current state
* (`current_state`) and performs the corresponding actions, and may also change the
* state to the next phase of the turn or game.
* 
* @note This function should be called continuously in the main game loop to
* ensure proper progression between states. Certain states, such as `WAIT_START` and
* `QUITTING`, do not actively perform actions in this function and rely on external
* events to transition.
*
* @details The states and their implemented transitions are:
* - `START`: Initializes the dice bag and advances to `READ_PLAYERS`.
* - `READ_PLAYERS`: Waits for at least two players to start the game.
* - `WELCOME`: Immediately transitions to `WAIT_START`, where it waits for manual start.
* - `WAIT_START`: Idle state; waits for player interaction to start.
* - `ROLLING`: Processes the roll and advances to `EVALUATE_ROLL`.
* - `EVALUATE_ROLL`: Evaluates the result of the rolled dice.
* - `END_TURN`: Ends the current turn and advances to `PLAYING` for the next one.
* - `LOSE_TURN`: Updates the turn loss state. * - `TIE_BREAK`: Reserved for tiebreaker logic (not implemented yet).
* - `QUITTING`: State reserved for termination by quitting (no logic active).
* - `END`: Ends the game, executing end logic.
* 
* @warning Make sure that helper functions called `initialize_dice_bag()`, 
* `update_turn_end()`, `update_playing()`, `update_evaluate__roll()`, and 
* `update_lose_turn()` are correctly implemented and update the game state 
* as needed. 
*/
void GameController::update(){ 
    switch (current_state) {
        case turnStates::START:
            initialize_dice_bag();
            current_state = turnStates::READ_PLAYERS;
            break;
        case turnStates::READ_PLAYERS:
            if (get_player_count() >= 2) {
                current_state = turnStates::WELCOME;
            }
            break;
        case turnStates::WELCOME:
            current_state = turnStates::WAIT_START;
            break;
        case turnStates::WAIT_START:
           // Waiting for the player to start the game manually
            break;
        case turnStates::END_TURN:
            update_turn_end();
            current_state = turnStates::PLAYING;
            break;
        case turnStates::END:
            update_end_game();
            break;
        case turnStates::ROLLING:
            update_playing();
            current_state = turnStates::EVALUATE_ROLL;
            break;
        case turnStates::QUITTING:
           //nothing here
            break;
        case turnStates::EVALUATE_ROLL:
            update_evaluate__roll();
            break;
        case turnStates::TIE_BREAK:
            //nothing here
            break;
        case turnStates::LOSE_TURN:
            update_lose_turn(); 
            break;
        default:
            break;
    }
}

/**
 * @brief Renders the game screen based on the current game state.
 * 
 * @note This function acts as a centralized dispatcher, calling the appropriate
 * rendering function for each state of the game.
 */
void GameController::render(){
   switch (current_state) {
        case turnStates::READ_PLAYERS:
            render_read_players();
            break;
        case turnStates::WELCOME:
            render_welcome();
            break;
        case turnStates::PLAYING:
            render_playing();
            break;
        case turnStates::END_TURN:
            render_return_dice();
            break;
        case turnStates::END:
        players.empty()? (render_empty_input()):(render_end_game());
            break;
        case turnStates::QUITTING:
            render_quitting();
            break;
        case turnStates::ROLLING:
            render_dice_roll();
            break;
        case turnStates::TIE_BREAK:
            render_tie();
            break;
        case turnStates::EVALUATE_ROLL:
            render_evaluate_roll();
            break;
        case turnStates::LOSE_TURN:
            render_lose_turn();
            break;        
        default:
            break;
    }
}

/**
 * @brief Checks whether the game has ended.
 * 
 * This function returns a boolean value indicating whether the game has reached its final state.
 * It is useful for controlling the main game loop, determining when the game should stop.
 * 
 * @return true If the current game state is `turnStates::END`, indicating the game is over.
 * @return false Otherwise, meaning the game is still in progress.
 */
bool GameController::game_over() {
    return current_state == turnStates::END;
}

/// @brief Splits a string by a given delimiter and returns the parts as a vector.
std::vector<std::string> GameController::tokenizer(const std::string& str, const std::string& token) {
    std::vector<std::string> output;

    size_t last_pos_piece = 0;
    size_t found_pos;

    while ((found_pos = str.find(token, last_pos_piece)) != std::string::npos) {
        output.push_back(str.substr(last_pos_piece, found_pos - last_pos_piece));
        last_pos_piece = found_pos + token.length();
    }

    output.push_back(str.substr(last_pos_piece));

    return output;
}

/// @brief Checks whether a string contains a valid integer representation.
bool GameController::is_valid_int(const std::string& str) {
    try {
        std::stoi(str);
        return true;
    } catch (const std::invalid_argument&) {
        return false;
    } catch (const std::out_of_range&) {
        return false;
    }
}

/// @brief Validates whether a string is a well-formed die face sequence (surrounded by quotes and with only valid characters).
bool GameController::are_valid_faces(const std::string& str) {
    if (str[0] != '\"' or str[str.size() - 1] != '\"') {
        return false;
    }

    for (auto i{1}; i < str.size() - 2; ++i) {
        if (str[i] != 'b' and str[i] != 'f' and str[i] != 's') {
            return false;
        }
    }

    return true;
}

/// @brief Removes inline comments starting with '#' from a configuration line.
void GameController::remove_comment(std::string& linha) {
    size_t pos = linha.find('#');
    if (pos != std::string::npos) {
        linha.erase(pos);  // apaga do '#' até o fim
    }
}