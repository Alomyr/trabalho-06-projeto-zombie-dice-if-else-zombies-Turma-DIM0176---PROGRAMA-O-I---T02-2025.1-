#include "turn.hpp"

/**
 * @brief Increments the count of brains in the turn.
 */
void turn::add_brains() {
    brain++;
}

/**
 * @brief Increments the count of shots in the turn.
 */
void turn::add_shots() {
    shots++;
}

/**
 * @brief Increments the count of footprints in the turn.
 */
void turn::add_fuga() {
    fugas++;
}

/**
 * @brief Returns the number of shots accumulated in the turn.
 * 
 * @return int Number of shots.
 */
int turn::get_shots() const { 
    return shots; 
}

/**
 * @brief Returns the number of brains accumulated in the turn.
 * 
 * @return int Number of brains.
 */
int turn::get_brains() const { 
    return brain; 
}

/**
 * @brief Returns the number of footprints accumulated in the turn.
 * 
 * @return int Number of footprints.
 */
int turn::get_fugas() const { 
    return fugas; 
}

/**
 * @brief Resets all counters and clears data related to the turn.
 * 
 * Sets brains, shots, and footprints counters to zero,
 * and clears the vectors of escaped dice and rolled dice faces.
 */
void turn::reset() {
    brain = 0;
    shots = 0;
    fugas = 0;
    dice_fuga.clear();
    dices.clear();
}

/**
 * @brief Adds a dice-to-face mapping for the turn.
 * 
 * @param d DiceToFace structure representing the die type and rolled face.
 */
void turn::add_face(DiceToFace d) {
    dices.push_back(d);
}

/**
 * @brief Returns the vector of dice and their rolled faces during the turn.
 * 
 * @return std::vector<DiceToFace> Vector containing dice with their obtained faces.
 */
std::vector<DiceToFace> turn::get_dice_to_face() {
    return dices;
}
