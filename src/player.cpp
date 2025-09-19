#include "player.hpp"
#include "turn.hpp"

/**
 * @brief Default destructor of the player class.
 * 
 * No special implementation, used for default cleanup.
 */
player::~player() {}

/**
 * @brief Returns the player's name.
 * 
 * @return std::string Current name of the player.
 */
std::string player::get_name() const {
    return name;
}

/**
 * @brief Sets a new name for the player.
 * 
 * @param new_name New string to be assigned as the player's name.
 */
void player::set_name_player(const std::string& new_name) {
    name = new_name;
}

/**
 * @brief Returns a reference to the `turn` object associated with the player.
 * 
 * Allows access and modification of the player's current turn state.
 * 
 * @return turn& Reference to the player's turn object.
 */
turn& player::get_turn() {
    return turns;
}
