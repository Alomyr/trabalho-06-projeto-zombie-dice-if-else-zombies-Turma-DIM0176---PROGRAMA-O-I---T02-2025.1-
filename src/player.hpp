#ifndef PLAYER_HPP
#define PLAYER_HPP

#include "turn.hpp"

#include <string>

/**
 * @brief Represents a player in the Zombie Dice game.
 * 
 * The class stores the player's name, unique identifier,
 * the number of turns played, and the current turn state.
 */
class player {
private:
    std::string name;           /**< Player's name. */
    turn turns;                 /**< Current turn state of the player. */
    std::size_t n_turns = 0;    /**< Number of turns played by the player. */
    std::size_t id_original;    /**< Unique identifier of the player. */

public:
    /**
     * @brief Constructor that initializes a player with a name and ID.
     * 
     * @param name Player's name.
     * @param id Unique identifier of the player.
     */
    player(std::string name, std::size_t id) : name{name}, id_original{id} {}

    /**
     * @brief Default destructor of the class.
     */
    ~player();

    /**
     * @brief Returns the player's name.
     * @return std::string Current name of the player.
     */
    std::string get_name() const;

    /**
     * @brief Sets a new name for the player.
     * @param name New name to be assigned.
     */
    void set_name_player(const std::string& name);

    /**
     * @brief Returns a reference to the player's current turn object.
     * @return turn& Reference to the player's turn.
     */
    turn& get_turn();

    /**
     * @brief Adds a player (unusual for this class, possibly removable).
     * 
     * @param p Player to be added (seems out of context in this class).
     */
    void push_back_player(const player& p);

    /**
     * @brief Increments the count of turns played.
     */
    void update_turns() { ++n_turns; }

    /**
     * @brief Returns the number of turns played by the player.
     * @return std::size_t Number of turns played.
     */
    std::size_t get_n_turns() const { return n_turns; }

    /**
     * @brief Returns the unique identifier of the player.
     * @return std::size_t Player's ID.
     */
    std::size_t get_id() const { return id_original; }
};

#endif
