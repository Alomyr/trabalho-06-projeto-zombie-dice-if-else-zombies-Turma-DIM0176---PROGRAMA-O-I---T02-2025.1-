#ifndef ZDIE_HPP
#define ZDIE_HPP

#include <string>
#include <vector>
#include <unordered_map>

/**
 * @class ZDie
 * @brief Represents a custom zombie die with specific faces.
 */
class ZDie {
private:
    /// String representing the die faces, where each char is a face. 
    std::string m_str_faces;

public:
    /// @brief Default constructor. Initializes with an empty face string.
    ZDie() : m_str_faces("") {}

    /**
     * @brief Constructs a die with the given face string.
     * @param str_faces A string representing the die faces.
     */
    ZDie(std::string str_faces) : m_str_faces{ str_faces } {}

    /**
     * @brief Returns the string representing the die faces.
     * @return A string with the die faces.
     */
    std::string get_faces();

    /**
     * @brief Rolls the die and returns a random face.
     * @return A character representing the rolled face.
     */
    char roll();
};

/**
 * @class DiceBag
 * @brief Manages the pool of dice used during gameplay.
 * 
 * @details Handles drawing, shuffling, resetting, and returning dice.
 */
class DiceBag {
private:
    /// The original set of dice used to reset the bag.
    std::vector<ZDie> m_original_bag;

    /// The current dice bag, modified throughout the game.
    std::vector<ZDie> m_dice_bag;

public:
    /**
     * @brief Constructs the dice bag with an initial set of dice.
     * @param dice_bag A vector of ZDie objects to fill the bag.
     */
    DiceBag(std::vector<ZDie> dice_bag) : m_original_bag{ dice_bag }, m_dice_bag{ dice_bag } {}

    /**
     * @brief Shuffles the current dice bag randomly.
     */
    void shuffle_bag();

    /**
     * @brief Draws a number of dice from the bag and returns them.
     * @param n Number of dice to draw.
     * @return A vector of drawn ZDie objects.
     */
    std::vector<ZDie> draw_faces(size_t n);

    /**
     * @brief Returns the current number of dice in the bag.
     * @return Number of remaining dice.
     */
    size_t get_size();

    /**
     * @brief Resets the dice bag to its original state.
     */
    void reset_bag();

    /**
     * @brief Returns a single die to the dice bag.
     * @param die The ZDie object to return.
     */
    void return_die(ZDie die);

    /**
     * @brief Returns all drawn dice back to the dice bag.
     */
    void return_all_dice();
};

/**
 * @enum DiceType
 * @brief Enum representing the type of zombie die.
 * 
 * @details Each die type has a different distribution of face outcomes.
 */
enum class DiceType {
    WEAK,
    STRONG,
    TOUGH
};

/**
 * @enum FaceType
 * @brief Enum representing the outcome on a die face.
 */
enum class FaceType {
    BRAIN,
    SHOT,
    FOOTPRINT
};

/**
 * @struct DiceToFace
 * @brief Combines a die type with the result of its rolled face.
 * 
 * Used to represent what die was rolled and what face was obtained.
 */
struct DiceToFace {
    DiceType dice_t; ///< Type of the die rolled
    FaceType face_t; ///< Resulting face outcome
};

/**
 * @brief Maps each DiceType to its corresponding emoji for display.
 */
extern std::unordered_map<DiceType, std::string> map_dice_to_emoji;

/**
 * @brief Maps each FaceType to its corresponding emoji for display.
 */
extern std::unordered_map<FaceType, std::string> map_face_to_emoji;

#endif