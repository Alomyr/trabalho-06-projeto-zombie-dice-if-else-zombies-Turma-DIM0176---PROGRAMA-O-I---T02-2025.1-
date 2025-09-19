#ifndef GAME_CONTROLLER
#define GAME_CONTROLLER

#include "zdie.hpp"
#include "player.hpp"

#include <cstddef>
#include <vector>
#include <unordered_map>

/**
* @brief Defines the states of the turn state machine in the Zombie Dice game.
* 
* @details
* The `turnStates` enumeration represents each phase that the game can take during its execution.
* The state machine transitions between these values ​​to control the logic and flow of plays.
* The following is a description of each state:
*
* - START: Initial state of the game. Responsible for configuring basic elements, such as the data bag.
* - READ_PLAYERS: Reading and player registration phase. Waits for input of each player's names or data.
* - EMPTY_INPUT: Intermediate state used when the user provides an empty input.
* - WELCOME: Game welcome screen, displayed after player registration.
* - WAIT_START: Waits for player confirmation (usually pressing Enter) to start the game.
* - PLAYING: Main state of the game, where the player decides whether to roll dice, hold points or quit.
* - ROLLING: Responsible for rolling the current player's dice.
* - HOLDING: Indicates that the player has chosen to hold their brains and pass the turn.
* - QUITTING: State used if the player wishes to quit the game. * - END_TURN: Marks the end of the current turn, prepares for player swaps, and updates scores.
* - TIE_BREAK: Special state activated when there is a tie at the end of the game.
* - EVALUATE_ROLL: After the roll, evaluates the results obtained (brains, shots, and escapes).
* - LOSE_TURN: Occurs when the player loses the turn by hitting 3 shots, without accumulating brains.
* - END: End state of the game. Displays the winner or ends after maximum rounds.
*/
enum class turnStates {
    /// game states
    START,
    READ_PLAYERS, 
    EMPTY_INPUT, 
    WELCOME, 
    WAIT_START,
    PLAYING, 
    ROLLING, 
    HOLDING,
    QUITTING, 
    END_TURN, 
    TIE_BREAK,
    EVALUATE_ROLL,
    LOSE_TURN, 
    END 
};

/**
* @brief Main class responsible for managing the flow of the Zombie Dice game.
* 
* The GameController class encapsulates the logic of the game's state machine, turn control,
* player handling, input processing, state updating, and rendering.
* It manages the progress of the game from player reading to completion, including
* ties and special plays.
*/
class GameController {
private:
    /// variables to game
    turnStates current_state; /// Current state of the game state machine
    std::vector<int> card; /// Vector representing the card
        
    std::vector<player> players; /// List of active players
    std::vector<player> c_player; ///vec copy
    DiceBag dice_bag; /// Dice bag used in the game

private:
    int shots_turn = 0; /// Counter of shots accumulated in the current turn
    int brains_turn = 0; /// Counter of brains accumulated in the current turn
    int leaks_turn = 0; /// Counter of leaks accumulated in the current turn
    int played = 0; /// Number of plays made (auxiliary)

    static int m_turn; /// Number of the current turn (shared between instances)

private:
    /// default game settings
    int n_weak_dice = 6;
    int n_strong_dice = 4;
    int n_tough_dice = 3;
    size_t max_players = 6;
    int brains_to_win = 13;
    int max_turns = 0;  // Value 0 means the game plays without limit of turns
    bool rodada_final = false;

    std::string weak_die_faces = "bbbffs";
    std::string strong_die_faces = "bbffss";
    std::string tough_die_faces  = "bffsss";

public:
/// @default_actions
///@{

    GameController();                               ///< Initializes the game controller.
    bool game_over();                               ///< Checks if the game is over.
    void process_events();                          ///< Processes the game events.
    void update();                                  ///< Updates the game state.
    void render();                                  ///< Renders the current game state.
    void parse_config(int argc, char* argv[]);      ///< Parses the game configuration.
    void initialize_dice_bag();                     ///< Initializes the dice bag with default dice.

///@}

    

public:
/// @internal_functions
///@{

    void push_back_player(const player& p);   ///< Adds a player to the list.
    bool all_players_same_turn() const;       ///< Checks if all players are on the same turn.
    void add_player(std::string line);        ///< Adds a player from a text line.
    void action_player_in_gamer();            ///< Performs the player's in-game action. `"gamer": Unknown word.`
    size_t get_player_count();                ///< Returns the number of players.
    void evaluate_winner();                   ///< Evaluates the winner after the game.
    bool has_winner() const;                  ///< Checks if there is already a winner.
    void tie_break();                         ///< Performs a tie-break between players.
    void tie();                               ///< Triggers a new dice draw.

///@}


/// @internal_functions path of turn
///@{

    void add_brain_turn(int b);        ///< Adds brains to the current turn.
    void add_shots_turn(int s);        ///< Adds shots to the current turn.
    void add_fuga_turn(int f);          ///< Adds escapes to the current turn. `"fuga": Unknown word.`
    void reset_turn();                 ///< Resets the turn data.
    void finish_turn();                ///< Ends the player's turn.
    size_t current_player_idx = 0;     ///< Current player index. `"indice": Unknown word.`

///@}

public:
/// @update_functions
///@{

    void update_read_input();          ///< Updates the game state while reading input.
    void update_playing();             ///< Updates the game state during the playing phase.
    void update_turn_end();            ///< Updates the game state at the end of a turn.
    void update_end_game();            ///< Updates the game state when the game ends.
    void update_evaluate__roll();      ///< Updates the state after evaluating a dice roll.
    void update_lose_turn();           ///< Updates the state when the player loses the turn.

///@}

public:
/// @process_functions
///@{

    void process_read_input();         ///< Processes input reading.
    void process_read_input_choice();  ///< Processes the player's choice during input.
    void process_read_input_quit();    ///< Processes the player's quit decision.
    void process_wait_for_enter();     ///< Waits for the player to press Enter.

///@}

public:
    /// Render functions

    /// @brief Renders the prompt to input player names.
    void render_read_players();

    /// @brief Renders the welcome screen and game instructions.
    void render_welcome();

    /// @brief Renders the message shown when user provides no input and quits before starting.
    void render_empty_input() const;

    /// @brief Renders the main game interface during a player's turn.
    void render_playing();

    /// @brief Renders the outcome of the most recent dice roll.
    void render_dice_roll();

    /// @brief Renders the screen showing dice being returned to the bag.
    void render_return_dice();

    /// @brief Renders the evaluation of a roll, allowing the player to decide the next action.
    void render_evaluate_roll();

    /// @brief Renders the confirmation prompt for quitting the game.
    void render_quitting() const;

    /// @brief Renders the screen shown when there is a tie between players.
    void render_tie();

    /// @brief Renders the message shown when a player loses their turn by taking too many shots.
    void render_lose_turn();

    /// @brief Renders the end-of-game screen announcing the winner.
    void render_end_game();

public:
/// @player_actions path of turn
///@{

    void handle_player_choice(char escolha); ///< Handles the player's choice. `"escolha": Unknown word.`
    void handle_rolling();                   ///< Handles the dice rolling process.
    void handle_quit();                      ///< Handles the player's quit action.
    void handle_next_player();               ///< Switches to the next player's turn.
    void handle_lose();                      ///< Handles the player's turn loss.
    void reset_fugas();                      ///< Resets the accumulated escapes. `"fugas": Unknown word.`

///@}

public:
    /// @brief Removes leading and trailing characters defined in `t` from the string `s`.
    /// @param s The string to be trimmed.
    /// @param t A C-style string containing the characters to remove (defaults to whitespace).
    inline void trim(std::string& s, const char* t = " \t\n\r\f\v") {
        s.erase(0, s.find_first_not_of(t));
        s.erase(s.find_last_not_of(t) + 1);
    };

    /// @brief Splits a string by a given delimiter and returns the parts as a vector.
    /// @param str The string to split.
    /// @param token The delimiter string.
    /// @return A vector containing the separated substrings.
    std::vector<std::string> tokenizer(const std::string& str, const std::string& token);

    /// @brief Checks whether a string contains a valid integer representation.
    /// @param str The string to validate.
    /// @return True if the string can be safely converted to an integer.
    bool is_valid_int(const std::string& str);

    /// @brief Validates whether a string is a well-formed die face sequence (surrounded by quotes and with only valid characters).
    /// @param str The string to check.
    /// @return True if the string is a valid die face definition.
    bool are_valid_faces(const std::string& str);

    /// @brief Maps each DiceType to its corresponding die face pattern (from config).
    std::unordered_map<DiceType, std::string> map_type_to_faces {
        {DiceType::WEAK, weak_die_faces},
        {DiceType::STRONG, strong_die_faces},
        {DiceType::TOUGH, tough_die_faces}
    };

    /// @brief Maps each die face pattern to its corresponding DiceType.
    /// @details Used to reverse the association made in map_type_to_faces.
    std::unordered_map<std::string, DiceType> map_faces_to_type {
        {weak_die_faces, DiceType::WEAK},
        {strong_die_faces, DiceType::STRONG},
        {tough_die_faces, DiceType::TOUGH}
    };

    /// @brief Removes inline comments starting with '#' from a configuration line.
    /// @param linha The line to process.
    void remove_comment(std::string& linha);
};

#endif