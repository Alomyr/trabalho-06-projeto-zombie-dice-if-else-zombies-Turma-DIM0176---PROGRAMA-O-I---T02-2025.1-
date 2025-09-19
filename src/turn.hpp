#ifndef TURN_HPP
#define TURN_HPP

#include "zdie.hpp"
#include <vector>

/**
 * @brief Represents the state of a player's turn, including rolled dice and results.
 * 
 * Tracks the number of shots, brains, and footprints accumulated,
 * as well as the dice currently in play and the history of the last roll.
 */
class turn {
private:
    int shots = 0;                        /**< Number of shots received this turn. */
    int brain = 0;                        /**< Number of brains collected this turn. */
    int fugas = 0;                       /**< Number of footprints (escaped dice) this turn. */
    std::vector<ZDie> dice_fuga;         /**< Dice that escaped and will be rerolled. */
    std::vector<DiceToFace> dices;       /**< History of rolled dice and their faces. */
    std::vector<DiceToFace> last_roll;   /**< Result of the last dice roll. */

public:
    /**
     * @brief Increments the count of shots.
     */
    void add_shots();

    /**
     * @brief Increments the count of brains.
     */
    void add_brains();

    /**
     * @brief Increments the count of footprints.
     */
    void add_fuga();

    /**
     * @brief Returns the total number of shots accumulated this turn.
     * @return int Number of shots.
     */
    int get_shots() const;

    /**
     * @brief Returns the total number of brains accumulated this turn.
     * @return int Number of brains.
     */
    int get_brains() const;

    /**
     * @brief Returns the total number of footprints accumulated this turn.
     * @return int Number of footprints.
     */
    int get_fugas() const;

    /**
     * @brief Adds a die to the list of escaped dice (to be rerolled).
     * @param df Constant reference to the escaped ZDie.
     */
    void add_dice_f(const ZDie& df);

    /**
     * @brief Returns a reference to the vector of escaped dice.
     * @return std::vector<ZDie>& Reference to the escaped dice vector.
     */
    std::vector<ZDie>& get_dice_f();

    /**
     * @brief Clears the list of escaped dice.
     */
    void clear_f();

    /**
     * @brief Adds a record of the die and face obtained in the turn.
     * @param d DiceToFace structure representing the die type and rolled face.
     */
    void add_face(DiceToFace d);

    /**
     * @brief Returns the vector with the history of rolled dice and their faces.
     * @return std::vector<DiceToFace> Vector with dice and faces.
     */
    std::vector<DiceToFace> get_dice_to_face();

    /**
     * @brief Resets counters and clears the turn data to start a new turn.
     */
    void reset();

    /**
     * @brief Sets the result of the last dice roll.
     * @param r Vector containing the last roll result.
     */
    void set_last_roll(const std::vector<DiceToFace>& r) { last_roll = r; }

    /**
     * @brief Returns the result of the last dice roll.
     * @return const std::vector<DiceToFace>& Vector with the last roll result.
     */
    const std::vector<DiceToFace>& get_last_roll() const { return last_roll; }
};

#endif
