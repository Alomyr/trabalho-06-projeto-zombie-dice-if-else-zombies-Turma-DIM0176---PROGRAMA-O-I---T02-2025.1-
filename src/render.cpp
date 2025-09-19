#include "game_controller.hpp"
#include "zdie.hpp"

#include <iomanip>
#include <iostream>
#include <sstream>

///@brief Renders the prompt to enter player names at the beginning of the game.
void GameController::render_read_players() {
    std::ostringstream out;

    out << "Before we begin, please enter the names of the players\n"
        << "in a single line, separated by comma. For example:\n"
        << ">>> Jack , Menace, Ultraz, Boris\n\n"
        << "Minimum of 2 player, maximum of " << max_players << " names.\n"
        << "Providing an empty line will end the game.\n"
        << ">>> ";

    std::cout << out.str();
}

/// @brief Renders the game welcome screen with instructions and player list.
void GameController::render_welcome() {
    std::ostringstream out;

    out << R"(
    ---> Welcome to the Zombie Dice game (v 0.1) <--
          -- copyright DIMAp/UFRN 2024-2025 --

The object of the jeopardy dice game Zombie Dice is to be the
first to eat )" << brains_to_win << R"( or more human brains in a turn.
Each player's turn consists of repeatedly rolling 3 dice.
A die may produce 3 outcomes: you ate a brain, the human escaped,
or you were shot!
If you get shot 3 or more times you die and lose all brains you
ate in that turn; then the turn goes to the next player.
However, if you decide to stop before get shot 3 times, you keep
the brains you ate.

>>> The players of the game are:
)";

    for (auto p : c_player) {
        out << "\"" << p.get_name() << "\"\n";
    }
  
    out << ">>> The player who will start the game is \"" << players[0].get_name() << "\"\n"
        << "Press <Enter> to start the match.\n";

    std::cout << out.str();
}

/// @brief Renders the message for empty input (player gives up before starting).
void GameController::render_empty_input() const {
    std::cout << R"(Sorry you wish to quit without playing the game.
==> [ See you next time! ] <==
)";
}

/// @brief Renders the current game state during a player's turn, including scoreboard, dice, and turn stats.
void GameController::render_playing() {
    std::ostringstream out;

    out << R"(->☣️[🧟‍♀️] Zombie Dice Delux, v 0.1 [🧟‍♀️]☣️<- 

+------------------+
|   Global Score   |
+------------------+
)";

    for (auto& p : players) {
        std::string pointer = (p.get_name() == players[current_player_idx].get_name()) ? "> " : "  ";
        out << pointer << p.get_name() << ":  ";

        out << "| ";
        for (int i = 0; i < card[p.get_id()] && i < brains_to_win; ++i) 
            out << "🧠";
        
        for (int i = 0; i < brains_to_win - card[p.get_id()]; ++i) 
            out << "♦ ";
        
        out << "| ";

        if (card[p.get_id()] > brains_to_win) {
            for (int i = 0; i < card[p.get_id()] - brains_to_win; ++i) {
                out << "🧠";
            }
        }

        out << "(" << card[p.get_id()] << "), # turns played: " << p.get_n_turns() << '\n';
    }
        out << "\nPlayer: \"" << players.front().get_name() << "\" | "
            << "Turn #: " << players.front().get_n_turns() + 1 << " | "
            << "Bag has: " << dice_bag.get_size() << " 🎲.\n\n";

        if (players.front().get_turn().get_dice_to_face().empty()) {
            out << R"(+--------------------+
|   Rolling Table    |
+--------------------+    
|      |      |      |
+------+------+------+
)"; 
    } else {
        out << "+--------------------------+\n" 
        << "|      Rolling Table       |\n"
        << "+--------------------------+\n"    
        << "| ";

        for (int i = players.front().get_turn().get_dice_to_face().size() - 3; i < players.front().get_turn().get_dice_to_face().size(); ++i) {
            out << map_face_to_emoji[players.front().get_turn().get_dice_to_face()[i].face_t]
                << "("
                << map_dice_to_emoji[players.front().get_turn().get_dice_to_face()[i].dice_t]
                << ") | ";
        }

        out << "\n+--------+--------+--------+\n";        
    }      

    out << "🧠: (" << players.front().get_turn().get_brains() << ")\n"
        << "💥: (" << players.front().get_turn().get_shots() << ")\n\n";
    
    out << R"(+--[ Message area ]---------------+
| Ready to play?                  |
|   <enter> - roll dices          |
|   H + <enter> - hold turn       |
|   Q + <enter> - quit game       |
+---------------------------------+
🧟> )";

    std::cout << out.str();
}

/// @brief Renders the dice roll result screen showing current player status and message area.
void GameController::render_dice_roll() {
    std::ostringstream out;

    out << "\n\nPlayer: \"" << players.front().get_name() << "\" | "
    << "Turn #: " << players.front().get_n_turns() + 1 << " | "
    << "Bag has: " << dice_bag.get_size() << " 🎲.\n\n";

    out << R"(+--------------------+
|   Rolling Table    |
+--------------------+    
|      |      |      |
+------+------+------+
)";

    out << "🧠: (" << players.front().get_turn().get_brains() << "\n"
        << "💥: (" << players.front().get_turn().get_shots() << "\n\n";

    out << "+--[ Message area ]---------------+\n"
        << "| Rolling outcome:                |\n"
        << "|   # brains you ate: " << players.front().get_turn().get_brains() << "           |\n"
        << "|   # shots that hit you: " << players.front().get_turn().get_shots() << "        |\n"
        << "| Press <enter> to continue.      |\n"
        << "+---------------------------------+\n\n";

    std::cout << out.str();
}

/// @brief Asks the user to confirm quitting the game.
void GameController::render_quitting() const {
    std::cout << "Do you really want to quit? (y/N)\n";
}

/// @brief Renders the message indicating a tie and the players involved in the tiebreak.
void GameController::render_tie() {
    std::ostringstream out;
    out << "+-[ Message area ]------------------------+\n"
        << "| We have a tie!                          |\n"
        << "| Players in tie break:                   |\n";
        
    for (auto i = 0; i < players.size(); ++i) {
        out << "|" << std::setw(1) << "\""
            << std::left << std::setw(39) << players[i].get_name()
            << "\"" << "|\n";
    }
        
    out << "| Press <enter> to continue.              |\n"
        << "+-----------------------------------------+\n"
        << " 🧟>";

    std::cout << out.str();
}

/// @brief Renders a message when the current player loses the turn by being shot 3 or more times.
void GameController::render_lose_turn() {
    std::cout << "Oh no, you died!\nYou got shot " << players.front().get_turn().get_shots() << " times.";
}

/// @brief Renders the end-of-game message and announces the winner.
void GameController::render_end_game() {
    std::cout << "Game over!\n";

    std::string winner;

    int c = 0;

    for (auto p : players) {
        if (card[p.get_id()] > c) {
            c = card[p.get_id()];
            winner = p.get_name();
        }
    }

    std::cout << ">>> The winner is \"" << winner << "\"\n\n";
    std::cout << "=> [ Thanks for playing. See you next time! ] <=\n\n";
}

/// @brief Renders the screen after dice are returned to the bag.
void GameController::render_return_dice() {
    std::ostringstream out;

    out << "\n\nPlayer: \"" << players.front().get_name() << "\" | "
        << "Turn #: " << players.front().get_n_turns() + 1 << " | "
        << "Bag has: " << dice_bag.get_size() << " 🎲.\n\n";

    if (players.front().get_turn().get_dice_to_face().empty()) {
        out << R"(+--------------------+
|   Rolling Table    |
+--------------------+    
|      |      |      |
+------+------+------+
)"; 
    } else {
        out << "(+--------------------+\n"
        << "|   Rolling Table    |\n"
        << "+--------------------+\n"    
        << "| ";

        for (int i = players.front().get_turn().get_dice_to_face().size() - 3; i < players.front().get_turn().get_dice_to_face().size(); ++i) {
            out << map_face_to_emoji[players.front().get_turn().get_dice_to_face()[i].face_t]
                << "("
                << map_dice_to_emoji[players.front().get_turn().get_dice_to_face()[i].dice_t]
                << ") | ";
        }

        out << "\n+------+------+------+\n";        
    }      

    out << "🧠: ";

    for (int i = players.front().get_turn().get_dice_to_face().size() - 3; i < players.front().get_turn().get_dice_to_face().size(); ++i) {
        if (players.front().get_turn().get_dice_to_face()[i].face_t == FaceType::BRAIN) {
            out << map_dice_to_emoji[players.front().get_turn().get_dice_to_face()[i].dice_t] << " ";
        }
    }

    out << "(" << players.front().get_turn().get_brains() << ")\n";

    out << "💥: ";

    for (int i = players.front().get_turn().get_dice_to_face().size() - 3; i < players.front().get_turn().get_dice_to_face().size(); ++i) {
        if (players.front().get_turn().get_dice_to_face()[i].face_t == FaceType::SHOT) {
            out << map_dice_to_emoji[players.front().get_turn().get_dice_to_face()[i].dice_t] << " ";
        }
    }

    out << "(" << players.front().get_turn().get_shots() << ")\n";

    out << "+--[ Message area ]---------------+\n"
        << "| Rolling outcome:                |\n"
        << "|   # brains you ate: " << players.front().get_turn().get_brains() << "           |\n"
        << "|   # shots that hit you: " << players.front().get_turn().get_shots() << "        |\n"
        << "| Press <enter> to continue.      |\n"
        << "+---------------------------------+\n\n";

    std::cout << out.str();
}

/// @brief Renders the result of the current roll to let the player decide the next move.
void GameController::render_evaluate_roll() {
    std::ostringstream out;

    out << "\n\nPlayer: \"" << players.front().get_name() << "\" | "
        << "Turn #: " << players.front().get_n_turns() + 1 << " | "
        << "Bag has: " << dice_bag.get_size() << " 🎲.\n\n";

    out << R"(+--------------------+
|   Rolling Table    |
+--------------------+    
|      |      |      |
+------+------+------+
)";

    out << "🧠: ";

    for (int i = players.front().get_turn().get_dice_to_face().size() - 3; i < players.front().get_turn().get_dice_to_face().size(); ++i) {
        if (players.front().get_turn().get_dice_to_face()[i].face_t == FaceType::BRAIN) {
            out << map_dice_to_emoji[players.front().get_turn().get_dice_to_face()[i].dice_t] << " ";
        }
    }

    out << "(" << players.front().get_turn().get_brains() << ")\n";

    out << "💥: ";

    for (int i = players.front().get_turn().get_dice_to_face().size() - 3; i < players.front().get_turn().get_dice_to_face().size(); ++i) {
        if (players.front().get_turn().get_dice_to_face()[i].face_t == FaceType::SHOT) {
            out << map_dice_to_emoji[players.front().get_turn().get_dice_to_face()[i].dice_t] << " ";
        }
    }
    
    out << R"(+--[ Message area ]---------------+
| Ready to play?                  |
|   <enter> - roll dices          |
|   H + <enter> - hold turn       |
|   Q + <enter> - quit game       |
+---------------------------------+
🧟> )";

    std::cout << out.str();
}